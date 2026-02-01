BUILD_DIR=build
include $(N64_INST)/include/n64.mk

src = main.c
assets_png = $(wildcard assets/*.png)

assets_ttf = $(wildcard assets/*.ttf)
assets_xm1 = $(wildcard assets/*.xm)
assets_xm2 = $(wildcard assets/*.XM)
assets_ym1 = $(wildcard assets/*.ym)
assets_ym2 = $(wildcard assets/*.YM)
assets_wav = $(wildcard assets/*.wav)
assets_conv = $(addprefix filesystem/,$(notdir $(assets_png:%.png=%.sprite))) \
			  $(addprefix filesystem/,$(notdir $(assets_xm1:%.xm=%.xm64))) \
              $(addprefix filesystem/,$(notdir $(assets_xm2:%.XM=%.xm64))) \
              $(addprefix filesystem/,$(notdir $(assets_ym1:%.ym=%.ym64))) \
              $(addprefix filesystem/,$(notdir $(assets_ym2:%.YM=%.ym64))) \
			  $(addprefix filesystem/,$(notdir $(assets_ttf:%.ttf=%.font64))) \
			  $(addprefix filesystem/,$(notdir $(assets_wav:%.wav=%.wav64)))


AUDIOCONV_FLAGS ?=
MKSPRITE_FLAGS ?=
MKFONT_FLAGS ?= --range 20-FF --range 0100-017F --range 0180-024F \
				--range 0370-03FF --range 0400-04FF --range 0500-052F \
				--range 0530-058F --range 0590-05FF --range 1E00-1EFF \
				--range 1F00-1FFF --range 2000-206F --range 2C80-2CFF \
				--range FF900-FF9FF --range FFAC0-FFBFF --range FFD00-FFDFF \
				--range FFE00-FFEFF --range F1900-F19FF --range 3040-30FF \
				--range 3000-303F --range 4E00-9FFF


all: musi_awen.z64

#WAV
filesystem/%.wav64: assets/%.wav
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	@$(N64_AUDIOCONV) --wav-compress 3 -o filesystem $<

#TTF
filesystem/%.font64: assets/%.ttf
	@mkdir -p $(dir $@)
	@echo "    [FONT] $@"
	$(N64_MKFONT) $(MKFONT_FLAGS) -o filesystem "$<"

#PNG
filesystem/%.sprite: assets/%.png
	@mkdir -p $(dir $@)
	@echo "    [SPRITE] $@"
	@$(N64_MKSPRITE) $(MKSPRITE_FLAGS) -o filesystem "$<"

#XM
filesystem/%.xm64: assets/%.xm
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	@$(N64_AUDIOCONV) $(AUDIOCONV_FLAGS) -o filesystem "$<"
filesystem/%.xm64: assets/%.XM
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	@$(N64_AUDIOCONV) $(AUDIOCONV_FLAGS) -o filesystem "$<"

#YM
filesystem/%.ym64: assets/%.ym
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	$(N64_AUDIOCONV) $(AUDIOCONV_FLAGS) -o filesystem "$<"
filesystem/%.ym64: assets/%.YM
	@mkdir -p $(dir $@)
	@echo "    [AUDIO] $@"
	$(N64_AUDIOCONV) $(AUDIOCONV_FLAGS) -o filesystem "$<"

$(BUILD_DIR)/musi_awen.dfs: $(assets_conv)
$(BUILD_DIR)/musi_awen.elf: $(src:%.c=$(BUILD_DIR)/%.o)

musi_awen.z64: N64_ROM_TITLE="soweli pi wawa nasa"
musi_awen.z64: $(BUILD_DIR)/musi_awen.dfs 

clean:
	rm -rf $(BUILD_DIR) musi_awen.z64

-include $(wildcard $(BUILD_DIR)/*.d)

.PHONY: all clean
