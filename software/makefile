.PHONY: all cpu cemu cemu-gui mem-edit masm test clean

CC		= g++
CFLAGS	= -Wall -Wextra -std=c++17 -Iinclude -Isrc/cemu-common -Isrc/common -Llib
LDFLAGS	= -lraylib
AR		= ar

SRC_DIR	= src
BLD_DIR	= build
TST_DIR	= test
INC_DIR	= include
LIB_DIR	= lib

SRC_CEMU		= $(wildcard $(SRC_DIR)/cemu/*.cpp)
SRC_CEMU_GUI	= $(wildcard $(SRC_DIR)/cemu-gui/*.cpp)
SRC_CEMU_COMMON	= $(wildcard $(SRC_DIR)/cemu-common/*.cpp)
SRC_COMMON		= $(wildcard $(SRC_DIR)/common/*.cpp)
SRC_MEM_EDIT	= $(wildcard $(SRC_DIR)/mem-edit/*.cpp)
SRC_MASM		= $(wildcard $(SRC_DIR)/masm/*.cpp)
SRC_TEST		= $(wildcard $(TST_DIR)/*.cpp)

INC_CEMU_GUI	= $(wildcard $(SRC_DIR)/cemu-gui/*.hpp)
INC_MASM		= $(wildcard $(SRC_DIR)/masm/*.hpp)
INC_COMMON		= $(wildcard $(SRC_DIR)/common/*.hpp)

# OBJ_CEMU		= $(patsubst $(SRC_DIR)/cemu/%.cpp,$(BLD_DIR)/%.o)
OBJ_CEMU_COMMON	= $(patsubst $(SRC_DIR)/cemu-common/%.cpp,$(BLD_DIR)/cemu-common/%.o,$(SRC_CEMU_COMMON))
OBJ_COMMON		= $(patsubst $(SRC_DIR)/common/%.cpp,$(BLD_DIR)/common/%.o,$(SRC_COMMON))

HEADERS			= $(wildcard $(INC_DIR)/*.hpp)
CEMU_HEADERS	= $(wildcard $(SRC_DIR)/cemu-common/*.hpp)

# All build target
all: cpu cemu cemu-gui mem-edit masm test

# Aliases for executable names
cemu: $(BLD_DIR)/cemu
cemu-gui: $(BLD_DIR)/cemu-gui
cemu-common: $(OBJ_CEMU_COMMON)
common: $(OBJ_COMMON)
mem-edit: $(BLD_DIR)/mem-edit
masm: $(BLD_DIR)/masm
test: $(BLD_DIR)/test
cpu: $(LIB_DIR)/libcpu.a

# Build cpu module
$(LIB_DIR)/libcpu.a: $(BLD_DIR)/cpu.o
	$(AR) rcs $@ $^

$(BLD_DIR)/cpu.o: $(SRC_DIR)/module-cpu/cpu.cpp $(INC_DIR)/cpu.hpp | $(BLD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Build cemu common object files
$(BLD_DIR)/cemu-common/%.o: $(SRC_DIR)/cemu-common/%.cpp $(CEMU_HEADERS) $(INC_DIR)/vardef.hpp | $(BLD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Build common object files
$(BLD_DIR)/common/%.o: $(SRC_DIR)/common/%.cpp $(SRC_DIR)/common/%.hpp $(INC_DIR)/vardef.hpp | $(BLD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Build targets for all binaries
$(BLD_DIR)/cemu: $(SRC_CEMU) $(HEADERS) $(OBJ_CEMU_COMMON) $(OBJ_COMMON) cpu | $(BLD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_CEMU) $(OBJ_CEMU_COMMON) $(OBJ_COMMON) -lcpu

$(BLD_DIR)/cemu-gui: $(SRC_CEMU_GUI) $(OBJ_CEMU_COMMON) $(OBJ_COMMON) $(HEADERS) $(INC_CEMU_GUI) cpu | $(BLD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_CEMU_GUI) $(OBJ_CEMU_COMMON) $(OBJ_COMMON) $(LDFLAGS) -lcpu

$(BLD_DIR)/mem-edit: $(SRC_MEM_EDIT) $(HEADERS) $(OBJ_COMMON) | $(BLD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_MEM_EDIT) $(OBJ_COMMON)

$(BLD_DIR)/masm: $(SRC_MASM) $(HEADERS) $(INC_MASM) | $(BLD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_MASM)

$(BLD_DIR)/test: $(SRC_TEST) $(OBJ_CEMU_COMMON) $(HEADERS) cpu | $(BLD_DIR)
	$(CC) $(CFLAGS) -o $@ $(SRC_TEST) $(OBJ_CEMU_COMMON) -lgtest -lgtest_main -lcpu

# Build target for the build directory
$(BLD_DIR):
	mkdir -p build
	mkdir -p build/cemu-common
	mkdir -p build/common

# Build target for cleaning up build folder
clean:
	rm -r build