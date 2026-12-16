# comipler variables
C = gcc
FLAGS = -Wall -O2
DEBUG_FLAGS = -Wall -O0 -g
FILES = src/main.c src/stack.c src/getFiles.c src/queue.c src/parseFile.c src/writers.c
BIN = qrdg

.PHONY: main clean help

# make debug build: used for just compiling new code
debug: debug_clean
	@mkdir -p build
	@echo '======================================================='
	@echo '=================   Building Binary   ================='
	@echo '======================================================='
	@echo
	$(C) $(DEBUG_FLAGS) $(FILES) -o build/$(BIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Debug Binary!!!'
	@echo 'Run Debug with valgrind --leak-check=yes path/to/debug_binary'

# make release build: used for release code compilation
# requires sudo
release: release_clean
	@echo '======================================================='
	@echo '=================   Building Binary   ================='
	@echo '======================================================='
	@echo
	$(C) $(FLAGS) $(FILES) -o /usr/local/bin/$(BIN)
	@echo
	@echo '======================================================='
	@echo
	@echo 'Finished Building Release Binary!!!'

# cleans debug build binary
debug_clean:
	@echo '======================================================='
	@echo '=================   Cleaning Build   =================='
	@echo '======================================================='
	@echo
	@rm -fv build/$(BIN)
	@echo

# cleans release build binary
# requires sudo
release_clean:
	@echo '======================================================='
	@echo '=================   Cleaning Build   =================='
	@echo '======================================================='
	@echo
	@rm -fv /usr/local/bin/$(BIN)
	@echo

# cleans the debug binary output
clean_output:
	@echo '======================================================='
	@echo '=================   Cleaning Output  =================='
	@echo '======================================================='
	@echo
	@rm -rv Quick-Reference-Documentation

help:
	@printf '%-30s # builds debug binary\n' 'make'
	@printf '%-30s # builds debug binary\n' 'make debug'
	@printf '%-30s # builds release binary\n' 'sudo make release'
	@printf '%-30s # cleans up debug build\n' 'make debug_clean'
	@printf '%-30s # cleans up release build\n' 'sudo make release_clean'
	@printf '%-30s # cleans up debug output\n' 'make clean_output'
	@echo
	@echo 'Note: release and release_clean require sudo because it works in /usr/local/bin/'
