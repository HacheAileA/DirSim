BIN_DIR=bin
BUILD_DIR=build
INCLUDE_DIR=include
SRC_DIR=src
WEB_DIR=web
EMCC?=emcc

CFLAGS=-Wall -O -g

SOURCES=$(wildcard $(SRC_DIR)/*.c)
OBJECTS=$(patsubst $(SRC_DIR)/%.c, $(BUILD_DIR)/%.o, $(SOURCES))
WASM_SOURCES=$(filter-out $(SRC_DIR)/main.c, $(SOURCES))

.PHONY: all wasm
all: $(BIN_DIR)/main

wasm:
	$(EMCC) $(WASM_SOURCES) -I$(INCLUDE_DIR) -O2 --no-entry \
		-sMODULARIZE=1 -sEXPORT_ES6=1 -sENVIRONMENT=web \
		-sEXPORTED_RUNTIME_METHODS=ccall \
		-sEXPORTED_FUNCTIONS=_dirs_init,_dirs_execute \
		-sALLOW_MEMORY_GROWTH=1 -o $(WEB_DIR)/dirsim.js

.PHONY: clean
clean:
	rm -f $(BIN_DIR)/*
	rm -f $(BUILD_DIR)/*.o


$(BIN_DIR)/main: $(OBJECTS)
	gcc $(CFLAGS) -o $(BIN_DIR)/main $(OBJECTS)

$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	gcc $(CFLAGS) -c $(SRC_DIR)/$*.c -o $(BUILD_DIR)/$*.o
