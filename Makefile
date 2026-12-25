# Project settings (paths relative to this Makefile, separated by spaces)
BOARD := DFRobot:samd:mzero_bl
INCLUDE_DIRS := src src/BSP src/Context src/Humidifier src/Humidifier/middleware src/TouchButton \
                src/TouchButton/middleware src/UI src/UI/middleware
DEFINES :=
C_FLAGS :=
CXX_FLAGS :=
LIB_DIRS :=
LIBS :=
LINK_FLAGS :=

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
all:
	@if not exist build\stage\src mkdir build\stage\src
	@copy /Y src\src.ino build\stage\src\src.ino >nul
	@mklink /J build\stage\src\src "%CD%\src"
	@$(CLI) compile $(CONFIG) --build-path build/cache --output-dir build \
	  --build-property "compiler.c.extra_flags=$(COMMON) $(C_FLAGS)" \
	  --build-property "compiler.cpp.extra_flags=$(COMMON) $(CXX_FLAGS)" \
	  --build-property "compiler.c.elf.extra_flags=$(LD)" \
	  --build-property "compiler.arm.cmsis.ldflags=-L{runtime.tools.CMSIS-4.5.0.path}/CMSIS/Lib/GCC/ $(LIB_FLAGS)" $(SKETCH) || (rmdir build\stage\src\src & exit /b 1)
	@rmdir build\stage\src\src
	@python tools/compdb.py

.PHONY: libs
libs:
	@$(CLI) lib install --config-file arduino-cli.yaml "TM1637@1.2.0" "Adafruit NeoPixel@1.16.0" "Adafruit FreeTouch Library@1.1.3"

upload: all
	$(CLI) upload $(CONFIG) --input-dir build --port "$(PORT)" $(SKETCH)
