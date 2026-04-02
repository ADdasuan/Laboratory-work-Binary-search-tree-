CC = gcc
CFLAGS = -Iinclude -Wall -Wextra -g
LDFLAGS = -lreadline
BIN_DIR = build
LIBRARY_DIR = library
SRC_DIR = src

# Файлы для библиотеки
LIBRARY_SRC_FILES = $(SRC_DIR)/struct_private.c $(SRC_DIR)/struct_public.c
LIBRARY_OBJ_FILES = $(LIBRARY_DIR)/struct_private.o $(LIBRARY_DIR)/struct_public.o
LIBRARY_TARGET = $(LIBRARY_DIR)/libstruct.a

# Файлы для программы
PROGRAM_SRC_FILES = $(SRC_DIR)/auxiliary.c $(SRC_DIR)/main.c $(SRC_DIR)/input_check.c $(SRC_DIR)/stack.c $(SRC_DIR)/timing.c
PROGRAM_OBJ_FILES = $(BIN_DIR)/auxiliary.o $(BIN_DIR)/main.o $(BIN_DIR)/input_check.o $(BIN_DIR)/stack.o $(BIN_DIR)/timing.o
PROGRAM_TARGET = $(BIN_DIR)/GO

# Цели по умолчанию
all: library program

# Независимая сборка библиотеки
library: $(LIBRARY_TARGET)

# Независимая сборка программы
program: $(PROGRAM_TARGET)

# Сборка программы
$(PROGRAM_TARGET): $(PROGRAM_OBJ_FILES) | $(LIBRARY_TARGET)
	$(CC) $(CFLAGS) $(PROGRAM_OBJ_FILES) -L$(LIBRARY_DIR) -lstruct -o $@ $(LDFLAGS)

# Сборка статической библиотеки
$(LIBRARY_TARGET): $(LIBRARY_OBJ_FILES)
	@mkdir -p $(LIBRARY_DIR)
	ar rcs $@ $^

# Правила компиляции для объектных файлов библиотеки (ТОЛЬКО библиотечные файлы)
$(LIBRARY_DIR)/struct_private.o: $(SRC_DIR)/struct_private.c
	@mkdir -p $(LIBRARY_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(LIBRARY_DIR)/struct_public.o: $(SRC_DIR)/struct_public.c
	@mkdir -p $(LIBRARY_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Правила компиляции для объектных файлов программы (ТОЛЬКО программные файлы)
$(BIN_DIR)/auxiliary.o: $(SRC_DIR)/auxiliary.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/main.o: $(SRC_DIR)/main.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/input_check.o: $(SRC_DIR)/input_check.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/stack.o: $(SRC_DIR)/stack.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

$(BIN_DIR)/timing.o: $(SRC_DIR)/timing.c
	@mkdir -p $(BIN_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# Очистка библиотеки
clean-library:
	rm -rf $(LIBRARY_DIR)/*

# Очистка программы
clean-program:
	rm -rf $(BIN_DIR)/*

# Полная очистка
clean: clean-library clean-program

.PHONY: all library program clean clean-library clean-program
