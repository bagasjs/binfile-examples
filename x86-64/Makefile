CC := clang
CFLAGS := -Wall -Wextra -pedantic -D_CRT_SECURE_NO_WARNINGS
LFLAGS :=

.PHONY: test dis gen

gen: result.bin

result.bin: gen-x86.exe
	@./gen-x86.exe

gen-x86.exe: gen-x86.c
	@$(CC) $(CFLAGS) -o $@ $^ $(LFLAGS)

test: test.bin
test.bin: test.s
	@nasm -fbin -o $@ $^

D ?= test.bin
dis: $(D)
	@ndisasm -b32 $(D) # Disassemble but as 32bit instructions

