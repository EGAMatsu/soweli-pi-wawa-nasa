#!/usr/bin/env python3

import argparse
import os
import struct
from uf2utils.file import UF2File
from uf2utils.family import Family

chunk_size_pot = 10
chunk_size = 1 << chunk_size_pot


def uncompressed_rom(rom_data):
    data = bytearray(0x8000 + len(rom_data))
    data[0:16] = 'picocart        '.encode()
    data[32768:] = rom_data
    return data


def compress_rom(rom_data):
    rom_data_mv = memoryview(rom_data)

    unique_chunks = []
    unique_chunks_map = {}
    chunk_mapping = []
    chunk_idx = 0
    for chunk in range(len(rom_data_mv) // chunk_size):
        chunk_data = rom_data_mv[chunk*chunk_size:(chunk+1)*chunk_size]
        if not chunk_data in unique_chunks_map:
            unique_chunks.append(chunk_data)
            unique_chunks_map[chunk_data] = chunk_idx
            chunk_mapping.append(chunk_idx)
            chunk_idx += 1
        else:
            chunk_mapping.append(unique_chunks_map[chunk_data])

    print(f"Found {len(unique_chunks)} unique chunks")

    unique_chunks_size = len(unique_chunks) * chunk_size
    chunk_mapping_size = len(chunk_mapping) * 2
    print(f"Chunk data size:      {unique_chunks_size / 1024:5.2f} kB")
    print(f"Mapping size:         {chunk_mapping_size / 1024:5.2f} kB")
    print(f"Total size:           {(unique_chunks_size + chunk_mapping_size) / 1024:5.2f} kB")

    romSize = len(rom_data)
    newSize = 0x8000 + unique_chunks_size
    ratio = newSize / romSize
    print(f"Compression ratio:    {ratio*100} %")

    # Header
    data = bytearray(0x8000 + unique_chunks_size)
    data[0:16] = 'picocartcompress'.encode()
    # Mappings
    offset = 16
    uint16 = struct.Struct("<H")
    for mapping in chunk_mapping:
        data[offset:(offset+2)] = uint16.pack(mapping)
        offset += 2
    # Chunks
    offset = 32768
    for chunk in unique_chunks:
        data[offset:(offset+chunk_size)] = chunk
        offset += chunk_size

    return data



if __name__ == '__main__':
    parser = argparse.ArgumentParser(description='Prepare .uf2 from .z64 rom')
    parser.add_argument(
        "--compress",
        dest="compress",
        action="store_true",
        help="Enable experimental compression",
    )
    parser.add_argument(
        "--flashsize",
        dest="flashsize",
        type=int,
        default=16,
        help="Specify size of flash chip (in MiB)",
    )
    parser.add_argument('rom', type=str)

    args = parser.parse_args()

    with open(args.rom, 'rb') as r:
        rom_data = r.read()

        print(f"Full ROM size:        {len(rom_data)} bytes")

        if args.compress:
            data = compress_rom(rom_data)
        else:
            data = uncompressed_rom(rom_data)
        
        newSize = len(data)
        lastAddr = 0x10030000 + newSize
        flashEnd = 0x10000000 + args.flashsize * 1024 * 1024
        requiredFlash = (0x30000 + newSize) / 1024 / 1024

        print(f"New size:             {len(data)} bytes")
        print(f"Address of last byte: 0x{lastAddr:08x} / 0x{flashEnd:08x}")
        print(f"Required flash fixed: {requiredFlash} MiB")
        if lastAddr > flashEnd:
            print(f"Flash overflow: the compressed ROM will not fit a {args.flashsize} MiB flash chip!")

        uf2_file = os.path.splitext(args.rom)[0] + '.uf2'
        uf2 = UF2File(board_family=Family.byName('RP2040').id, fill_gaps=False)
        uf2.append_payload(data, start_offset=0x10030000, block_payload_size=256)
        uf2.to_file(uf2_file)
        print(f'Wrote rom contents to {uf2_file}')
