CFLAGS ?= -std=c11 -Wall -Wextra
SRC    := $(wildcard src/*.c)
HDR    := $(wildcard src/*.h)

ifeq ($(OS),Windows_NT)
  EXE := .exe
endif
BIN    := simulateur$(EXE)

.PHONY: all test clean

all: $(BIN)

$(BIN): $(SRC) $(HDR)
	$(CC) $(CFLAGS) -o $@ $(SRC)

# Lance chaque exemple et vérifie la sortie attendue
test: $(BIN)
	@echo 5      | ./$(BIN) examples/factorielle.asm | grep -q "Sortie : 120" && echo "OK  factorielle.asm    (5! = 120)"
	@echo 10     | ./$(BIN) examples/fibonacci.asm   | grep -q "Sortie : 34"  && echo "OK  fibonacci.asm      (10 termes)"
	@printf '3\n8\n' | ./$(BIN) examples/maximum.asm | grep -q "Sortie : 8"   && echo "OK  maximum.asm        (max(3, 8) = 8)"
	@echo 4      | ./$(BIN) examples/carres.asm      | grep -q "Sortie : 30"  && echo "OK  carres.asm         (1+4+9+16 = 30)"
	@./$(BIN) examples/erreur_syntaxe.asm | grep -q "Erreur syntaxe ligne 4" && echo "OK  erreur_syntaxe.asm (erreur detectee ligne 4)"

clean:
	rm -f simulateur simulateur.exe binaire.txt hexa.txt
