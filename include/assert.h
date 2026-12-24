#ifndef ASSERT_H
#define ASSERT_H

/*
 * ASSERT(c): the game's assert, as rac3-decomp's include/assert.h. A test that
 * fails executes `break 1`, which no compiler here can emit from C. The disc
 * always has a nop as its second word (func_00147AE0, func_00147AF0,
 * func_00147088), also in front of a return, so the assembler must keep the pair
 * together. Use it only where the disc has this trap.
 */
#define ASSERT(c) do { if (!(c)) __asm__ __volatile__(".set push\n\t.set noreorder\n\tbreak 1\n\tnop\n\t.set pop"); } while (0)

#endif
