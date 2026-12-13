#include "asm_func.h"

/*
 * Hand-written EE system call entries. Each loads the selector directly
 * into $3 and executes syscall without a compiler prologue. SN GCC cannot
 * express this kernel calling convention in ordinary C.
 */
#define EE_SYSCALL(id) "    addiu $3, $0, " #id "\n    syscall\n    jr $31\n    nop\n"

ASM_FUNC(func_00126790, EE_SYSCALL(1));
ASM_FUNC(func_001267A0, EE_SYSCALL(2));
ASM_FUNC(func_001267B0, EE_SYSCALL(3));
ASM_FUNC(func_001267C0, EE_SYSCALL(4));
ASM_FUNC(func_001267D0, EE_SYSCALL(5));
ASM_FUNC(func_001267E0, EE_SYSCALL(6));
ASM_FUNC(func_001267F0, EE_SYSCALL(7));
ASM_FUNC(func_00126800, EE_SYSCALL(8));
ASM_FUNC(func_00126810, EE_SYSCALL(9));
ASM_FUNC(func_00126820, EE_SYSCALL(10));
ASM_FUNC(func_00126830, EE_SYSCALL(11));
ASM_FUNC(func_00126840, EE_SYSCALL(12));
ASM_FUNC(func_00126850, EE_SYSCALL(13));
ASM_FUNC(func_00126860, EE_SYSCALL(14));
ASM_FUNC(func_00126870, EE_SYSCALL(15));
ASM_FUNC(func_00126880, EE_SYSCALL(16));
/* A second entry point uses the same selector. */
ASM_FUNC(func_00126890, EE_SYSCALL(16));
ASM_FUNC(func_001268A0, EE_SYSCALL(17));
ASM_FUNC(func_001268B0, EE_SYSCALL(18));
/* A second entry point uses the same selector. */
ASM_FUNC(func_001268C0, EE_SYSCALL(18));
ASM_FUNC(func_001268D0, EE_SYSCALL(19));
ASM_FUNC(func_001268E0, EE_SYSCALL(20));
ASM_FUNC(func_001268F0, EE_SYSCALL(21));
ASM_FUNC(func_00126900, EE_SYSCALL(22));
ASM_FUNC(func_00126910, EE_SYSCALL(23));
ASM_FUNC(func_00126920, EE_SYSCALL(252));
ASM_FUNC(func_00126930, EE_SYSCALL(253));
ASM_FUNC(func_00126940, EE_SYSCALL(-26));
ASM_FUNC(func_00126950, EE_SYSCALL(-27));
ASM_FUNC(func_00126960, EE_SYSCALL(-28));
ASM_FUNC(func_00126970, EE_SYSCALL(-29));
ASM_FUNC(func_00126980, EE_SYSCALL(-254));
ASM_FUNC(func_00126990, EE_SYSCALL(-255));
ASM_FUNC(func_001269A0, EE_SYSCALL(32));
