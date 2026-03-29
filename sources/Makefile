#-*- mode: makefile; indent-tabs-mode: t; coding: utf-8; show-trailing-whitespace: t -*-
# Makefile
#
# Copyright 2022-2026 Angelo Rossi <angelo.rossi.homelab@gmail.com>
#
# Redistribution and use in source and binary forms, with or without
# modification, are permitted provided that the following conditions are met:
#
# 1. Redistributions of source code must retain the above copyright notice,
#    this list of conditions and the following disclaimer.
#
# 2. Redistributions in binary form must reproduce the above copyright notice,
#    this list of conditions and the following disclaimer in the documentation
#    and/or other materials provided with the distribution.
#
# 3. Neither the name of the copyright holder nor the names of its contributors
#    may be used to endorse or promote products derived from this software
#    without specific prior written permission.
#
# THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS "AS IS"
# AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT LIMITED TO, THE
# IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A PARTICULAR PURPOSE
# ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT HOLDER OR CONTRIBUTORS BE
# LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL, SPECIAL, EXEMPLARY, OR
# CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT LIMITED TO, PROCUREMENT OF
# SUBSTITUTE GOODS OR SERVICES; LOSS OF USE, DATA, OR PROFITS; OR BUSINESS
# INTERRUPTION) HOWEVER CAUSED AND ON ANY THEORY OF LIABILITY, WHETHER IN
# CONTRACT, STRICT LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE)
# ARISING IN ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
# POSSIBILITY OF SUCH DAMAGE.

# Some utilities
OS=${shell uname -s}

# Debug enabled
DEBUG=1
DAC_DEBUG=

# Defines verbose
VERBOSE=

# Defines the target name.
TARGET=synchro

# Linker script name.
LINKER_SCRIPT=${TARGET}

# Defines the part type that this project uses.
PART=STM32H735IGK6

# Set the processor variant, the architecture and float ABI.
CPU=cortex-m7
#FPU=fpv5-sp-d16
FPU=fpv5-d16
ARCH=armv7e-m+fp
FLOAT_ABI=hard

# Some micro constants
# External clocks (0 not present)
LSE_VALUE=32768
HSE_VALUE=25000000

# Internal clocks (0 not present)
HSI_VALUE=64000000
HSI48_VALUE=48000000
CSI_VALUE=4000000
LSI_VALUE=32000
#USE_HSI48_CLOCK=1

# Is a toolchain defined?
ifndef TOOLCHAIN
TOOLCHAIN=gnu
endif

# Prefix for gnu toolchain.
ifeq ($(OS),Linux)
PREFIX=arm-none-eabi
else
ifeq ($(OS),OpenBSD)
PREFIX=arm-openbsd-gnueabi
else
ifeq ($(OS),FreeBSD)
PREFIX=arm-none-eabi
else
$(error "Unkown OS.")
endif
endif
endif

# The project main programming language.
LANGUAGE=C++

# Optimization level
OPTIMIZATION=0

# The base directory for ST libraries.
ROOT=..

# Where to find source files that do not live in this directory.
SOURCES_PATH=${ROOT}/sources

# Libraries path
LIBRARIES_PATH=${ROOT}/libraries

# Scripts path
SCRIPTS_PATH=${ROOT}/scripts

# Firmware images path
IMAGES_PATH=${ROOT}/images

# Where to find header files that do not live in the source directory.
INCLUDES_PATH+=${ROOT}/includes

# Include common Makefile definitions.
include ${ROOT}/Makefile.global

# The default rule, which causes the Vibro Application to be built.
all: ${TOOLCHAIN}
all: ${TOOLCHAIN}/${TARGET}.elf

# List rule
lst: all
lst: ${TOOLCHAIN}/${TARGET}.lst

# The hex rule.
hex: all
hex: ${TOOLCHAIN}/${TARGET}.hex

# The bin rule.
bin: all
bin: ${TOOLCHAIN}/${TARGET}.bin

# The flash rule.
flash: all bin
flash:
	@if [ 'x${VERBOSE}' = x ];			\
	then						\
		echo " [ FLASH TARGET ] ${FLASHER}";	\
	else						\
		echo "${FLASHER} ${FLASHER_FLAGS}";	\
	fi
	@${FLASHER} ${FLASHER_FLAGS}

flashdemo:
	@if [ 'x${VERBOSE}' = x ];				\
	then							\
		echo " [ FLASH ST DEMO FIRMWARE ] ${FLASHER}";	\
	else							\
		echo "${FLASHER} ${DEMO_FLASHER_FLAGS}";	\
	fi
	@${FLASHER} ${DEMO_FLASHER_FLAGS}

dump:
	@if [ 'x${VERBOSE}' = x ];			\
	then						\
		echo " [ DUMP TARGET ] ${FLASHER}";	\
	else						\
		echo "${FLASHER} ${DUMPER_FLAGS}";	\
	fi
	@${FLASHER} ${DUMPER_FLAGS}

debug:
	@if [ 'x${VERBOSE}' = x ];			\
	then						\
		echo " [ DEBUG ] ${DEBUGGER}";		\
	else						\
		echo "${DEBUGGER} ${DEBUGGER_FLAGS}";	\
	fi
	@${DEBUGGER} ${DEBUGGER_FLAGS}

# The rule to clean out all the build products.
clean:
	@if [ 'x${VERBOSE}' = x ];                              \
	then                                                    \
	     echo " [ CLEAN ] ${<}";			        \
	else                                                    \
	     echo "rm -rf ${TOOLCHAIN} ${wildcard *~} ${<}";	\
	fi
	@rm -rf ${TOOLCHAIN} ${wildcard *~} ${<}

# The rule which creates the .o and executable directory.
${TOOLCHAIN}:
	@if [ 'x${VERBOSE}' = x ];		\
	then					\
		echo " [ MKDIR ] ${TOOLCHAIN}";	\
	else					\
		echo "mkdir -p ${TOOLCHAIN}";	\
	fi
	@mkdir -p ${TOOLCHAIN}

# Rules for building the system code.
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/startup.o
#${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/syscalls.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/error.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/device.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/core_cm7.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/atomic.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_it.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_rcc.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_crs.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_syscfg.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_pwr.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_axi.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_flash.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_rtc.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_gpio.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_hsem.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_otg_hs.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_i2c.o
#${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_usart.o
#${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_eth.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_dac.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_adc.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_tim.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_dmamux.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_dma.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_spi.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_octospim.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_octospi.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_ltdc.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/stm32h7xx_rng.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/system.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/lock.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/usb_config.o
#${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/syscalls.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/ota5180a.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/kernel.o
${TOOLCHAIN}/${TARGET}.elf: ${TOOLCHAIN}/main.o

# Code entry.
ENTRY_${TARGET}=Reset_Handler

# Include the automatically generated dependency files.
ifneq (${MAKECMDGOALS},clean)
        -include ${wildcard ${TOOLCHAIN}/*.d} __dummy__
endif
# DO NOT DELETE

# end of file Makefile.
