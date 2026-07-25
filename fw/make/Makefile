##############################################################################
BUILD = build
BIN = keyboard

##############################################################################
.PHONY: all directory clean size

CC = arm-none-eabi-gcc
OBJCOPY = arm-none-eabi-objcopy
SIZE = arm-none-eabi-size
MKDIR = mkdir

CFLAGS += -W -Wall --std=gnu11 -Os
CFLAGS += -fno-diagnostics-show-caret
CFLAGS += -fdata-sections -ffunction-sections
CFLAGS += -funsigned-char -funsigned-bitfields
CFLAGS += -mcpu=cortex-m0plus -mthumb
CFLAGS += -MD -MP -MT $(BUILD)/$(*F).o -MF $(BUILD)/$(@F).d
CFLAGS += -flto
#CFLAGS += -nostdlib
CFLAGS += -ffreestanding
CFLAGS += -fno-tree-loop-distribute-patterns
CFLAGS += -fno-jump-tables

LDFLAGS += -mcpu=cortex-m0plus -mthumb
LDFLAGS += -Wl,--gc-sections
LDFLAGS += -Wl,--script=../linker/samd11d14.ld
LDFLAGS += -flto
#LDFLAGS += -nostdlib

INCLUDES += \
  -I../include \
  -I..

SRCS += \
  ../main.c \
  ../scan.c \
  ../logic.c \
  ../mouse.c \
  ../macro.c \
  ../timer.c \
  ../debug.c \
  ../spritz.c \
  ../usb_std.c \
  ../usb_hid.c \
  ../backlight.c \
  ../usb_samd11.c \
  ../usb_descriptors.c \
  ../startup_samd11.c \

DEFINES += \
  -D__SAMD11D14AM__ \
  -DDONT_USE_CMSIS_INIT \
  -DF_CPU=48000000

CFLAGS += $(INCLUDES) $(DEFINES)

OBJS = $(addprefix $(BUILD)/, $(notdir %/$(subst .c,.o, $(SRCS))))

all: directory $(BUILD)/$(BIN).elf $(BUILD)/$(BIN).hex $(BUILD)/$(BIN).bin size

$(BUILD)/$(BIN).elf: $(OBJS)
	@echo LD $@
	@$(CC) $(LDFLAGS) $(OBJS) $(LIBS) -o $@

$(BUILD)/$(BIN).hex: $(BUILD)/$(BIN).elf
	@echo OBJCOPY $@
	@$(OBJCOPY) -O ihex $^ $@

$(BUILD)/$(BIN).bin: $(BUILD)/$(BIN).elf
	@echo OBJCOPY $@
	@$(OBJCOPY) -O binary $^ $@

%.o:
	@echo CC $@
	@$(CC) $(CFLAGS) $(filter %/$(subst .o,.c,$(notdir $@)), $(SRCS)) -c -o $@

directory:
	@$(MKDIR) -p $(BUILD)

size: $(BUILD)/$(BIN).elf
	@echo size:
	@$(SIZE) -t $^

clean:
	@echo clean
	@-rm -rf $(BUILD)

dfu: $(BUILD)/$(BIN).bin
	@echo DFU $^
	@cp $(BUILD)/$(BIN).bin $(BUILD)/$(BIN).dfu
	@dfu-suffix -a $(BUILD)/$(BIN).dfu -v ffff -p ffff -d ffff

prog: $(BUILD)/$(BIN).dfu
	@dfu-util -w -R -a app -D $(BUILD)/$(BIN).dfu

prog_swd: $(BUILD)/$(BIN).bin
	edbg -b -t samd11 -pv -f $(BUILD)/$(BIN).bin -s FFDE3DB2

-include $(wildcard $(BUILD)/*.d)


