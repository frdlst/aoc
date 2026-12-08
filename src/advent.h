#ifndef ADVENT_H
#define ADVENT_H

// GCC-ism
#define EMBED(name, file) \
	__asm__(".section .rodata\n" #name ": .incbin \"" file "\"\n.byte 0\n.previous"); \
	extern const char name[];

#endif
