# Makefile pour GESTION-ETUDIANTS
# Projet de gestion d'étudiants en C

# Variables
CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -g
TARGET = gestion_etudiants
SOURCES = main.c fonctions.c
HEADERS = fonctions.h structs.h
OBJECTS = $(SOURCES:.c=.o)

# Règle par défaut
all: $(TARGET)

# Compilation du programme principal
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET)

# Compilation des fichiers objets
%.o: %.c $(HEADERS)
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage
clean:
	rm -f $(OBJECTS) $(TARGET)

# Installation (optionnel)
install: $(TARGET)
	cp $(TARGET) /usr/local/bin/

# Désinstallation
uninstall:
	rm -f /usr/local/bin/$(TARGET)

# Exécution
run: $(TARGET)
	./$(TARGET)

# Debug
debug: CFLAGS += -DDEBUG
debug: $(TARGET)

# Aide
help:
	@echo "Makefile pour GESTION-ETUDIANTS"
	@echo ""
	@echo "Commandes disponibles:"
	@echo "  make        - Compile le programme"
	@echo "  make run    - Compile et exécute le programme"
	@echo "  make clean  - Supprime les fichiers objets et l'exécutable"
	@echo "  make debug  - Compile avec les flags de debug"
	@echo "  make help   - Affiche cette aide"

# Déclaration des dépendances
main.o: main.c fonctions.h structs.h
fonctions.o: fonctions.c fonctions.h structs.h

.PHONY: all clean install uninstall run debug help
