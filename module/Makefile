# LuigiOS module Makefile — builds our module against a PongoOS checkout.
# Expected layout: this folder lives at  pongoOS/example/luigios/
# (so ../../newlib and ../../apple-include resolve into the PongoOS tree).

ifndef $(HOST_OS)
	ifeq ($(OS),Windows_NT)
		HOST_OS = Windows
	else
		HOST_OS := $(shell uname -s)
	endif
endif

ifeq ($(HOST_OS),Darwin)
	EMBEDDED_CC         ?= xcrun -sdk iphoneos clang
	STRIP               ?= strip
	STAT                ?= stat -L -f %z
else
ifeq ($(HOST_OS),Linux)
	EMBEDDED_CC         ?= clang
	EMBEDDED_LDFLAGS    ?= -fuse-ld=/usr/bin/ld64
	STRIP               ?= cctools-strip
	STAT                ?= stat -L -c %s
endif
endif

DEP                     := ../../newlib
LIB                     := $(DEP)/aarch64-none-darwin
BUILD                   := build

EMBEDDED_LD_FLAGS       ?= -nostdlib -static -Wl,-fatal_warnings -Wl,-dead_strip -Wl,-Z $(EMBEDDED_LDFLAGS)
EMBEDDED_CC_FLAGS       ?= --target=arm64-apple-ios12.0 -Wall -Wunused-label -Werror -O3 -flto -ffreestanding -U__nonnull -nostdlibinc -DTARGET_OS_OSX=0 -DTARGET_OS_MACCATALYST=0 -I$(LIB)/include $(EMBEDDED_LD_FLAGS) $(EMBEDDED_CFLAGS)

MODULE_LDFLAGS       ?= -Wl,-kext
MODULE_CC_FLAGS      ?= -I../../apple-include/ -I../include/ $(MODULE_LDFLAGS)

MODULE_C             := main.c

.PHONY: all clean

all: $(BUILD)/luigios

$(BUILD)/luigios: Makefile $(MODULE_C)
	mkdir -p $(BUILD)
	$(EMBEDDED_CC) -o $@ $(EMBEDDED_CC_FLAGS) $(MODULE_CC_FLAGS) $(MODULE_C)

clean:
	rm -rf $(BUILD)
