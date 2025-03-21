CC = gcc
CFLAGS = -Wall -Wextra -std=c99
OBJ_DIR = obj
SRC_DIR = src
BIN_DIR = bin

all: $(BIN_DIR)/projet

# Création de l'exécutable
$(BIN_DIR)/projet: $(OBJ_DIR)/main.o $(OBJ_DIR)/card.o $(OBJ_DIR)/player.o $(OBJ_DIR)/board.o $(OBJ_DIR)/interface.o
	$(CC) $(CFLAGS) -o $(BIN_DIR)/projet $^

# Compilation des fichiers .c en .o
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c
	$(CC) $(CFLAGS) -c -o $@ $<

board.o: $(OBJ_DIR)/board.o
card.o: $(OBJ_DIR)/card.o
interface.o: $(OBJ_DIR)/interface.o
player.o: $(OBJ_DIR)/player.o

# Nettoyage
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN_DIR)/projet

.PHONY: doc

# Générer la documentation avec Doxygen
doc:
	doxygen ./doc/Doxyfile


