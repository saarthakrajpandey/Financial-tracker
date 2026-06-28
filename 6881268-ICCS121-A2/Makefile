# 1. Tells make that these are commands and not files
.PHONY: all clean dist

# 2. gcc Compilation
all:
	gcc src/main.c src/transaction.c src/file_reader.c -Iinclude -o release/fintrack

# 3. clean wipes out binary files
clean:
	rm -f release/fintrack
	rm -rf dist/
	rm -rf *.dSYM

# 4. creates a compressed zip file
dist: clean
	mkdir -p dist
	zip -r dist/fintrack.zip src include logs report Makefile