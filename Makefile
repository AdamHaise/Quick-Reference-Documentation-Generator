# comipler variables
C = gcc
FLAGS = -Wall -O2
FILES = src/main.c src/stack.c src/getFiles.c src/queue.c src/parseFile.c src/writers.c
BIN = qrdg

.PHONY: main clean help

# make main build: used for just compiling new code
main: clean
	@mkdir -p build
	@echo '======================================================='
	@echo '=================   Building Binary   ================='
	@echo '======================================================='
	@echo
	$(C) $(FLAGS) $(FILES) -o build/$(BIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Binary!!!'

# just cleans build directory
clean:
	@echo '======================================================='
	@echo '=================   Cleaning Build   =================='
	@echo '======================================================='
	@echo
	@rm -fv build/$(BIN)
	@echo

clean_output:
	@echo '======================================================='
	@echo '=================   Cleaning Output  =================='
	@echo '======================================================='
	@echo
	@rm -rv Quick-Reference-Documentation

help:
	@printf '%-20s # builds binary\n' 'make'
	@printf '%-20s # builds binary\n' 'make main'
	@printf '%-20s # cleans up build\n' 'make clean'
	@printf '%-20s # cleans up output\n' 'make clean_output'
