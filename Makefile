# Early makefile for Casio Loopy (Kasami, August 2023)
# Based on Wonderful Toolchain package for SuperH

# Normal use: "make clean && make"

VERSION=0.9.1
PROJECTNAME = petris

# Memory sizes; should use K/M suffix or decimal integer
# Cart battery-backed save RAM, most have at least 8K if any
# "Floopy Drive" flash cart has 128K
SRAMSIZE = 8K
# Allocated stack size, increase if necessary
STACKSIZE = 2K

EMU=LoopyMSE
# Toolchain programs
WONDERFUL_TOOLCHAIN ?= /opt/wonderful
TOOLBIN ?= $(WONDERFUL_TOOLCHAIN)/toolchain/gcc-sh-elf/bin/
#TOOLBIN =
PREFIX ?= sh-elf-
#PREFIX = sh1-none-elf-
CC  = $(TOOLBIN)$(PREFIX)gcc
CXX = $(TOOLBIN)$(PREFIX)g++
LD  = $(TOOLBIN)$(PREFIX)ld
OBJ = $(TOOLBIN)$(PREFIX)objcopy

# File manipulation progs
MV     = mv
MKDIR  = mkdir -p
RMDIR  = rm -rf
FIXROM = /usr/bin/env python3 $(TOOLSDIR)/fixrom.py # Change to "python" if necessary

# File/dir locations
TOOLSDIR = ./tools
SRCDIR = ./src
BINDIR = ./build
INCDIR = ./inc
OBJDIR = ./obj
RESDIR = ./res
RES_SRCDIR    = $(RESDIR)
GBDK_SRCDIR   = $(SRCDIR)/gbdk
LOOPY_SRCDIR   = $(SRCDIR)/loopy
# Resource source asset:
RES_ASSET_DIR     = $(RESDIR)/exported
RES_GENERATED_DIR = $(RESDIR)/generated
# Resulting binary
ROM    = $(BINDIR)/petris.bin

# Basic compile options
OPTIMIZE = -Os
# OPTIMIZE = -O3
LIBS =

# Below here probably doesn't need to be touched

LDSCRIPT = $(TOOLSDIR)/loopy.ld

PACKAGE_DIR = "../build_archive/CasioLoopy/$(VERSION)"

# C Source/object lists
SRCS_C = $(wildcard $(SRCDIR)/*.c)
OBJS_C = $(patsubst $(SRCDIR)/%.c,$(OBJDIR)/%.o,$(SRCS_C))
RES_SRCS_C = $(wildcard $(RES_SRCDIR)/*.c)
RES_OBJS_C = $(patsubst $(RES_SRCDIR)/%.c,$(OBJDIR)/%.o,$(RES_SRCS_C))
GBDK_SRCS_C = $(wildcard $(GBDK_SRCDIR)/*.c)
GBDK_OBJS_C = $(patsubst $(GBDK_SRCDIR)/%.c,$(OBJDIR)/%.o,$(GBDK_SRCS_C))
LOOPY_SRCS_C = $(wildcard $(LOOPY_SRCDIR)/*.c)
LOOPY_OBJS_C = $(patsubst $(LOOPY_SRCDIR)/%.c,$(OBJDIR)/%.o,$(LOOPY_SRCS_C))

# Asm Source/object lists
SRCS_S = $(wildcard $(SRCDIR)/*.s)
OBJS_S = $(patsubst $(SRCDIR)/%.s,$(OBJDIR)/%.o,$(SRCS_S))
LOOPY_SRCS_S = $(wildcard $(LOOPY_SRCDIR)/*.s)
LOOPY_OBJS_S = $(patsubst $(LOOPY_SRCDIR)/%.s,$(OBJDIR)/%.o,$(LOOPY_SRCS_S))

ALL_OBJS = $(OBJS_S) $(LOOPY_OBJS_S) $(OBJS_C) $(RES_OBJS_C) $(GBDK_OBJS_C) $(LOOPY_OBJS_C)

CFLAGS  = $(OPTIMIZE) -g -gdwarf-4
CFLAGS += -m1 -mrenesas
CFLAGS += -ffreestanding
CFLAGS += -falign-functions=4 -ffunction-sections -fdata-sections
CFLAGS += -fomit-frame-pointer -fno-asynchronous-unwind-tables -fno-unwind-tables
CFLAGS += -Wstack-usage=$(shell numfmt --from=iec $(STACKSIZE)) -I$(INCDIR) -I$(RES_SRCDIR)
CFLAGS += -MMD -MP # Header file dependency output (-MMD) for Makefile use + per-header Phony rules (-MP)

# CFLAGS += -S -fverbose-asm 

CXXFLAGS = -std=c++23 -fno-exceptions -fno-non-call-exceptions -fno-rtti -fno-threadsafe-statics

SIZEDEFS  = -Wl,--defsym=SRAMSIZE=$(SRAMSIZE)
SIZEDEFS += -Wl,--defsym=STACKSIZE=$(STACKSIZE)

LDFLAGS  = -nostartfiles -nolibc -Wl,--gc-sections -Wl,--no-warn-rwx-segment -Wl,--orphan-handling=error -Wl,--print-memory-usage
LDFLAGS += $(SIZEDEFS) -Wl,-T $(LDSCRIPT) $(LIBS)
LDFLAGS +=  -Xlinker -Map=$(ROM).map 

# Dependencies from headers (using output from -MMD -MP)
DEPS = $(ALL_OBJS:%.o=%.d)


.PHONY: clean rom

all: rom

rom: $(ROM)

%.elf:
	$(CC) $(LDFLAGS) $^ -o $@
-include $(DEPS)

%.bin: %.elf
	$(OBJ) -O binary $< $@
	$(FIXROM) $(ROM)

$(ROM:.bin=.elf): $(ALL_OBJS)

$(OBJDIR)/%.o: $(SRCDIR)/%.s | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/%.o: $(LOOPY_SRCDIR)/%.s | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@


$(OBJDIR)/%.o: $(SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/%.o: $(SRCDIR)/%.cpp | $(OBJDIR)
	$(CXX) $(CFLAGS) $(CXXFLAGS) -c $< -o $@
$(OBJDIR)/%.o: $(RES_SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/%.o: $(GBDK_SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@
$(OBJDIR)/%.o: $(LOOPY_SRCDIR)/%.c | $(OBJDIR)
	$(CC) $(CFLAGS) -c $< -o $@


$(OBJDIR):
	$(MKDIR) $@

run:
	$(EMU) $(ROM)

clean:
	$(RM) $(BINDIR)/*
	$(RM) $(OBJDIR)/*

assets-clean:
	rm -f $(RESDIR)/*.c $(RESDIR)/*.h $(RESDIR)/*.png

# TODO: detection of changes and auto rebuilding from that
assets:
	$(TOOLSDIR)/tilepalquant   $(RES_ASSET_DIR)/intro_cat.png            -o $(RES_GENERATED_DIR)/intro_cat_out.png -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_GENERATED_DIR)/intro_cat_out.png    -o $(RESDIR)/intro_cat_out.c -use_metafile
	#$(TOOLSDIR)/tilepalquant   $(RES_ASSET_DIR)/intro_screen.png         -o $(RES_GENERATED_DIR)/intro_screen_out.png -use_metafile
	#$(TOOLSDIR)/png2asset      $(RES_GENERATED_DIR)/intro_screen_out.png -o $(RESDIR)/intro_screen_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out.png     -o $(RESDIR)/intro_screen_out.c -use_metafile
	$(TOOLSDIR)/tilepalquant   $(RES_ASSET_DIR)/intro_logo.png           -o $(RES_GENERATED_DIR)/intro_logo_out.png -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_GENERATED_DIR)/intro_logo_out.png   -o $(RESDIR)/intro_logo_out.c -use_metafile
	#$(TOOLSDIR)/tilepalquant   $(RES_ASSET_DIR)/font_8x16.png            -o $(RES_GENERATED_DIR)/font_8x16_out.png -use_metafile
	#$(TOOLSDIR)/png2asset      $(RES_GENERATED_DIR)/font_8x16_out.png    -o $(RESDIR)/font_8x16_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/font_8x16_out.png    -o $(RESDIR)/font_8x16_out.c -use_metafile
	$(TOOLSDIR)/png2reducedrgb $(RES_ASSET_DIR)/intro_clouds_dark.png    -o $(RESDIR)/intro_clouds_dark_out.c -use_metafile
	$(TOOLSDIR)/png2reducedrgb $(RES_ASSET_DIR)/intro_clouds_light.png   -o $(RESDIR)/intro_clouds_light_out.c -use_metafile
	$(TOOLSDIR)/png2reducedrgb $(RES_ASSET_DIR)/popup_dialog.png         -o $(RESDIR)/popup_dialog.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_and_special_tiles.png -o $(RESDIR)/pet_and_special_tiles_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/font_8x8_nums_pet_colored.png -o $(RESDIR)/font_8x8_nums_pet_colored_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_frog.png       -o $(RESDIR)/pet_border_frog_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_axelotl.png    -o $(RESDIR)/pet_border_axelotl_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_bear.png       -o $(RESDIR)/pet_border_bear_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_cat.png        -o $(RESDIR)/pet_border_cat_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_dog.png        -o $(RESDIR)/pet_border_dog_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_fish.png       -o $(RESDIR)/pet_border_fish_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_snake.png      -o $(RESDIR)/pet_border_snake_out.c -use_metafile
# 	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/pet_border_snake_dark.png -o $(RESDIR)/pet_border_snake_dark_out.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal2.png -o $(RESDIR)/intro_screen_out_pal2.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal3.png -o $(RESDIR)/intro_screen_out_pal3.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal4.png -o $(RESDIR)/intro_screen_out_pal4.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal5.png -o $(RESDIR)/intro_screen_out_pal5.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal6.png -o $(RESDIR)/intro_screen_out_pal6.c -use_metafile
# 	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal7.png -o $(RESDIR)/intro_screen_out_pal7.c -use_metafile
# 	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal8.png -o $(RESDIR)/intro_screen_out_pal8.c -use_metafile
	$(TOOLSDIR)/png2asset      $(RES_ASSET_DIR)/intro_screen_out_pal9.png -o $(RESDIR)/intro_screen_out_pal9.c -use_metafile


package:
	mkdir -p "$(PACKAGE_DIR)"
	zip -j -9 "$(PACKAGE_DIR)/$(VERSION)_$(PROJECTNAME)_casio_loopy.zip" $(ROM) README.md LICENSE  LICENSE-FONT  LICENSE-GBDK-Compat-code  LICENSE-LOOPY-TEMPLATE  LICENSE-Petris LICENSE-MIDI-NAMES
