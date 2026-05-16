# =========================================
# MINI COMPILER MAKEFILE
# Flex + Bison + GCC
# =========================================

CC = gcc
FLEX = flex
BISON = bison

TARGET = compiler.exe

SRC = lex.yy.c parser.tab.c symboltable.c tac.c assembly.c

# =========================================
# Default Target
# =========================================

all: build

# =========================================
# Build Compiler
# =========================================

build:
	$(FLEX) lexer.l
	$(BISON) -d parser.y
	$(CC) $(SRC) -o $(TARGET)

# =========================================
# Run Compiler
# =========================================

run:
	.\$(TARGET) < input.txt

# =========================================
# Clean Generated Files
# =========================================

clean:
	del /Q lex.yy.c
	del /Q parser.tab.c
	del /Q parser.tab.h
	del /Q $(TARGET)