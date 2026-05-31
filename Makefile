CC = gcc
FLEX = flex
BISON = bison
SHELL := powershell.exe
TARGET = compiler.exe

SRC = lex.yy.c parser.tab.c

all: build

build:
	$(FLEX) lexer.l
	$(BISON) -d parser.y
	$(CC) $(SRC) -o $(TARGET)

run:
	./$(TARGET) < input.txt

clean:
	del /Q lex.yy.c
	del /Q parser.tab.c
	del /Q parser.tab.h
	del /Q $(TARGET)