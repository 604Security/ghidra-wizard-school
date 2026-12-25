# Ghidra Wizard School. "make" builds the game, "make test" checks it.
CC ?= gcc
# -O0, -g and no-pie keep the program easy to read in Ghidra. The prefix map keeps your folder names out of it.
CFLAGS = -std=c11 -O0 -g -Wall -Wextra -Wpedantic -Werror -fno-pie -fno-stack-protector \
         -fcf-protection=none -ffile-prefix-map=$(CURDIR)=.

build/year1: src/year1.c src/common.c src/common.h Makefile
	mkdir -p build
	$(CC) $(CFLAGS) -no-pie -o $@ src/year1.c src/common.c

# Refresh the ready-made program that is kept in the repo. Run this after changing src/.
.PHONY: release play test test-release clean
release: test
	mkdir -p game
	cp build/year1 game/year1
	cd game && sha256sum year1 > SHA256SUMS
	$(MAKE) test-release
play: build/year1
	./build/year1
test: build/year1
	python3 -m unittest discover -s tests -v
test-release:
	cd game && sha256sum -c SHA256SUMS
	GAME=game/year1 python3 -m unittest discover -s tests
clean:
	rm -rf build
