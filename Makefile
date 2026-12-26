# Project settings (paths relative to this Makefile, separated by spaces)
BOARD := DFRobot:samd:mzero_bl
INCLUDE_DIRS := src src/BSP src/Context src/Humidifier src/Humidifier/middleware src/TouchButton \
                src/TouchButton/middleware src/UI src/UI/middleware
INCLUDE_DIRS += src/Sensor src/Sensor/middleware
GPIO_CSV := src/BSP/boardGPIO.csv
GPIO_HEADER := build/generated/boardGPIO.h
INCLUDE_DIRS += $(dir $(GPIO_HEADER))
DEFINES :=
C_FLAGS :=
CXX_FLAGS :=
LIB_DIRS :=
LIBS :=
LINK_FLAGS :=

# Microchip Touch v3.12.0 (SAMD21 acquisition + Cortex-M0+ TouchKey).
# git clone --depth 1 --branch v3.12.0 https://github.com/Microchip-MPLAB-Harmony/touch.git sdk/QTouch
QTOUCH_DIR := sdk/QTouch/src
INCLUDE_DIRS += $(QTOUCH_DIR)
LIB_DIRS += $(QTOUCH_DIR)/libraries
LIBS += :qtm_acq_samd21_0x0024.X.a :qtm_touch_key_cm0p_0x0002.X.a

# FreeRTOS-Kernel V11.3.3. Stage only the Cortex-M0+ port and one heap.
RTOS := sdk/FreeRTOS-Kernel
RTOS_PORT := $(RTOS)/portable/GCC/ARM_CM0
INCLUDE_DIRS += src/FreeRTOS $(RTOS)/include $(RTOS_PORT)
RTOS_SOURCES := $(addprefix $(RTOS)/,tasks.c queue.c list.c timers.c event_groups.c stream_buffer.c) \
                $(RTOS_PORT)/port.c $(RTOS_PORT)/portasm.c $(RTOS)/portable/MemMang/heap_4.c

# Arduino compiles the sketch's src/ subtree recursively.
SHELL := cmd.exe
.SHELLFLAGS := /c
export ARDUINO_DIRECTORIES_DATA := $(CURDIR)/sdk/data
export ARDUINO_DIRECTORIES_DOWNLOADS := $(CURDIR)/sdk/downloads
export ARDUINO_DIRECTORIES_USER := $(CURDIR)/sdk/sketchbook
CLI := sdk\arduino-cli.exe
CONFIG := --config-file arduino-cli.yaml --fqbn $(BOARD)
SKETCH := build/stage/src
COMMON := $(addprefix -I,$(abspath $(INCLUDE_DIRS))) $(addprefix -D,$(DEFINES))
LD := $(addprefix -L,$(abspath $(LIB_DIRS))) $(LINK_FLAGS)
LIB_FLAGS := $(addprefix -l,$(LIBS)) -larm_cortexM0l_math

.PHONY: all upload
all: $(GPIO_HEADER) $(addprefix $(SKETCH)/,$(notdir $(RTOS_SOURCES)))
	@copy /Y src\src.ino build\stage\src\src.ino >nul
	@mklink /J build\stage\src\src "%CD%\src"
	@$(CLI) compile $(CONFIG) --build-path build/cache --output-dir build \
	  --build-property "compiler.c.extra_flags=$(COMMON) $(C_FLAGS)" \
	  --build-property "compiler.cpp.extra_flags=$(COMMON) $(CXX_FLAGS)" \
	  --build-property "compiler.c.elf.extra_flags=$(LD)" \
	  --build-property "compiler.arm.cmsis.ldflags=-L{runtime.tools.CMSIS-4.5.0.path}/CMSIS/Lib/GCC/ $(LIB_FLAGS)" $(SKETCH) || (rmdir build\stage\src\src & exit /b 1)
	@rmdir build\stage\src\src
	@python tools/compdb.py $(RTOS_SOURCES)

.PHONY: gpio
gpio: $(GPIO_HEADER)

$(GPIO_HEADER): $(GPIO_CSV) tools/generateGPIO.py
	@python tools/generateGPIO.py "$<" "$@"

# Compile SDK sources under the same Arduino board flags as the application.
vpath %.c $(sort $(dir $(RTOS_SOURCES)))
$(SKETCH)/%.c: %.c | $(SKETCH)
	@copy /Y "$(subst /,\,$<)" "$(subst /,\,$@)" >nul

$(SKETCH):
	@mkdir build\stage\src

.PHONY: libs
libs:
	@$(CLI) lib install --config-file arduino-cli.yaml "TM1637@1.2.0" "Adafruit NeoPixel@1.16.0"

upload: all
	$(CLI) upload $(CONFIG) --input-dir build --port "$(PORT)" $(SKETCH)
