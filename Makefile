# Makefile

V ?= 0
ifeq ($(V),1)
Q :=
else
Q := @
MAKEFLAGS += --no-print-directory
endif

.DEFAULT_GOAL := all

# Build in parallel by default, one job per CPU core. An explicit -j wins.
ifeq ($(filter -j%,$(MAKEFLAGS)),)
MAKEFLAGS += -j$(shell nproc)
endif

# Set toolchain location here
TOOLCHAIN ?= $(HOME)/.local/opt/arm-gnu-toolchain-14.2.rel1-x86_64-arm-none-eabi/bin
export PATH := $(TOOLCHAIN):$(PATH)

# Check for correct toolchain
ifeq ($(wildcard $(TOOLCHAIN)/arm-none-eabi-gcc),)
$(error Arm toolchain not found in $(TOOLCHAIN), see README)
endif

CC := arm-none-eabi-gcc

# --- Explicit, curated source lists -----------------------------------------
# Add a line here, not a new rule, when another file joins the build.

CORE_SRCS := \
	Core/Src/comms.c \
	Core/Src/crc.c \
	Core/Src/display.c \
	Core/Src/dma.c \
	Core/Src/gpio.c \
	Core/Src/i2c.c \
	Core/Src/main.c \
	Core/Src/quadspi.c \
	Core/Src/sdmmc.c \
	Core/Src/spi.c \
	Core/Src/stm32h7xx_hal_msp.c \
	Core/Src/stm32h7xx_it.c \
	Core/Src/syscalls.c \
	Core/Src/sysmem.c \
	Core/Src/system_stm32h7xx.c \
	Core/Src/tim.c \
	Core/Src/ts.c \
	Core/Src/usart.c

STARTUP_SRCS := \
	startup_stm32h743xx.s

HAL_DIR  := Drivers/STM32H7xx_HAL_Driver
HAL_SRCS := $(addprefix $(HAL_DIR)/Src/, \
	stm32h7xx_hal.c \
	stm32h7xx_hal_cortex.c \
	stm32h7xx_hal_crc.c \
	stm32h7xx_hal_crc_ex.c \
	stm32h7xx_hal_dma.c \
	stm32h7xx_hal_dma_ex.c \
	stm32h7xx_hal_exti.c \
	stm32h7xx_hal_flash.c \
	stm32h7xx_hal_flash_ex.c \
	stm32h7xx_hal_gpio.c \
	stm32h7xx_hal_hsem.c \
	stm32h7xx_hal_i2c.c \
	stm32h7xx_hal_i2c_ex.c \
	stm32h7xx_hal_mdma.c \
	stm32h7xx_hal_mmc.c \
	stm32h7xx_hal_mmc_ex.c \
	stm32h7xx_hal_pwr.c \
	stm32h7xx_hal_pwr_ex.c \
	stm32h7xx_hal_qspi.c \
	stm32h7xx_hal_rcc.c \
	stm32h7xx_hal_rcc_ex.c \
	stm32h7xx_hal_sd.c \
	stm32h7xx_hal_sd_ex.c \
	stm32h7xx_hal_spi.c \
	stm32h7xx_hal_spi_ex.c \
	stm32h7xx_hal_tim.c \
	stm32h7xx_hal_tim_ex.c \
	stm32h7xx_hal_uart.c \
	stm32h7xx_hal_uart_ex.c \
	stm32h7xx_ll_delayblock.c \
	stm32h7xx_ll_sdmmc.c)

TOUCH_SRCS := \
	Drivers/ft6336u/ft6336.c \
	Drivers/ft6336u/ft6336_reg.c

UI_SRCS := \
	Drivers/ui/actions.c \
	Drivers/ui/images.c \
	Drivers/ui/screens.c \
	Drivers/ui/styles.c \
	Drivers/ui/ui.c \
	Drivers/ui/vars.c \
	Drivers/ui/fonts/ui_font_cdu_font_20.c \
	Drivers/ui/fonts/ui_font_viper_disp_font_bold_14.c

# LVGL lists its own sources: CSRCS (.c) and ASRCS (.S). It also appends to
# CFLAGS, so this has to stay above the CFLAGS assignment below.
LVGL_PATH := Drivers/lvgl
include $(LVGL_PATH)/lvgl.mk

# --- Flags -------------------------------------------------------------------

MCU_FLAGS := -mcpu=cortex-m7 -mthumb -mfpu=fpv5-d16 -mfloat-abi=hard
DEFS      := -DUSE_PWR_LDO_SUPPLY -DUSE_HAL_DRIVER -DSTM32H743xx
OPT       ?= -Og
COMMON_FLAGS := $(MCU_FLAGS) $(DEFS) -std=gnu11 -g3 $(OPT) -ffunction-sections -fdata-sections -Wall -fstack-usage --specs=nano.specs

# Absolute because CFLAGS is handed to a recursive 'make -C $(DISCO_DIR)',
# where relative paths would resolve against the wrong directory.
PROJECT_INCLUDES := \
	-I$(abspath .) \
	-I$(abspath Core/Inc) \
	-I$(abspath $(HAL_DIR)/Inc) \
	-I$(abspath $(HAL_DIR)/Inc/Legacy) \
	-I$(abspath Drivers/CMSIS/Device/ST/STM32H7xx/Include) \
	-I$(abspath Drivers/CMSIS/Include) \
	-I$(abspath Drivers) \
	-I$(abspath Drivers/ui) \
	-I$(abspath Drivers/ft6336u) \
	-I$(abspath $(LVGL_PATH))

# discostick_common's own -I flags are owned by its Makefile; files compiled
# here that also need them get them from this list.
DISCO_DIR      := Drivers/discostick_common
DISCO_INCLUDES := -I$(DISCO_DIR) -I$(DISCO_DIR)/Inc -I$(DISCO_DIR)/3rd_party/littlefs -I$(DISCO_DIR)/3rd_party/nanoprintf

CFLAGS          := $(COMMON_FLAGS) $(PROJECT_INCLUDES)
TOP_OWNED_FLAGS := $(CFLAGS) $(DISCO_INCLUDES)
ASFLAGS         := $(MCU_FLAGS) $(DEFS) $(PROJECT_INCLUDES) -g3 -x assembler-with-cpp

# --- Build layout ------------------------------------------------------------
# Objects mirror the source tree: Core/Src/main.c -> build/Core/Src/main.o

BUILD_DIR       := build
DISCO_BUILD_DIR := $(abspath $(BUILD_DIR)/discostick_common)

C_SRCS       := $(CORE_SRCS) $(HAL_SRCS) $(TOUCH_SRCS) $(UI_SRCS) $(CSRCS)
C_OBJS       := $(C_SRCS:%.c=$(BUILD_DIR)/%.o)
ASM_OBJS     := $(STARTUP_SRCS:%.s=$(BUILD_DIR)/%.o) $(ASRCS:%.S=$(BUILD_DIR)/%.o)
ALL_TOP_OBJS := $(C_OBJS) $(ASM_OBJS)

include $(DISCO_DIR)/sources.mk
DISCO_OBJS := \
	$(DISCO_COMMON_SRCS:Src/%.c=$(DISCO_BUILD_DIR)/%.o) \
	$(DISCO_COMMON_3P_SRCS:3rd_party/littlefs/%.c=$(DISCO_BUILD_DIR)/littlefs/%.o)

LDSCRIPT := STM32H743XG_FLASH.ld
ELF      := $(BUILD_DIR)/discostick_controller.elf
MAP      := $(BUILD_DIR)/discostick_controller.map

.PHONY: all discostick_common size list-objects flash compdb clean
all: size

# Always re-enters the library's own Makefile; whether anything actually
# recompiles is entirely up to its own .o/.d timestamps.
discostick_common:
	$(Q)$(MAKE) -C $(DISCO_DIR) -f Makefile CC=$(CC) CFLAGS="$(CFLAGS)" BUILD_DIR=$(DISCO_BUILD_DIR)

$(DISCO_OBJS): discostick_common
	@:

# --- Compile -----------------------------------------------------------------

$(BUILD_DIR)/%.o: %.c Makefile
	@mkdir -p $(@D)
	$(Q)$(CC) $(TOP_OWNED_FLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: %.s Makefile
	@mkdir -p $(@D)
	$(Q)$(CC) $(ASFLAGS) -MMD -MP -c $< -o $@

$(BUILD_DIR)/%.o: %.S Makefile
	@mkdir -p $(@D)
	$(Q)$(CC) $(ASFLAGS) -MMD -MP -c $< -o $@

-include $(ALL_TOP_OBJS:.o=.d)

# --- Link --------------------------------------------------------------------

$(ELF): $(ALL_TOP_OBJS) $(DISCO_OBJS) $(LDSCRIPT) Makefile
	@echo "Linking $@"
	$(Q)$(CC) -o $@ $(ALL_TOP_OBJS) $(DISCO_OBJS) \
		$(MCU_FLAGS) -T$(LDSCRIPT) --specs=nano.specs --specs=nosys.specs \
		-Wl,-Map=$(MAP),--cref -Wl,--gc-sections -Wl,-z,noexecstack \
		-Wl,--start-group -lc -lm -Wl,--end-group

# Capacities from $(LDSCRIPT) -- update here if its memory layout changes.
size: $(ELF)
	@arm-none-eabi-size -A -d $(ELF) | awk -v elf=$(ELF) ' \
		function row(name, used, cap) { printf "  %-17s: %7d / %7d bytes  (%5.1f%%)\n", name, used, cap, used/cap*100 } \
		$$3 >= 134217728 && $$3 < 135266304 { flash += $$2 } \
		$$1 == ".data"                      { flash += $$2 } \
		$$3 >= 135266304 && $$3 < 136314880 { flash2 += $$2 } \
		$$3 >= 536870912 && $$3 < 537001984 { dtcm += $$2 } \
		$$3 >= 603979776 && $$3 < 604504064 { ram += $$2 } \
		$$3 >= 805306368 && $$3 < 805601280 { d2 += $$2 } \
		$$3 >= 939524096 && $$3 < 939589632 { d3 += $$2 } \
		END { \
			printf "\n==================== Build Summary ====================\n"; \
			printf "  Binary : %s\n", elf; \
			row("Flash", flash, 524288); \
			row("Flash bank 2", flash2, 524288); \
			row("RAM (D1)", ram, 524288); \
			row("RAM_D2 (buf1)", d2, 294912); \
			row("RAM_D3 (buf2)", d3, 65536); \
			if (dtcm) row("DTCM", dtcm, 131072); \
			printf "=======================================================\n"; \
		}'

list-objects:
	@echo "discostick_common objects:"
	@for f in $(DISCO_OBJS); do echo "  $$f"; done
	@echo "top-level objects:"
	@for f in $(ALL_TOP_OBJS); do echo "  $$f"; done

flash: all
	$(Q)bash $(DISCO_DIR)/scripts/flash.sh $(ELF) controller

compdb:
	@echo "Performing clean build"
	$(Q)$(MAKE) clean
	bear -- $(MAKE) -j20

clean:
	@rm -rf $(BUILD_DIR)
	@echo "Cleaned build directory"
