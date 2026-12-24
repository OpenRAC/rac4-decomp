#include "common.h"
#include "asm_func.h"

/* System call 86 (set_tlb_entry), hand-written as those of system_calls.c. */
ASM_FUNC(func_008010E8,
    "    addiu $3, $0, 0x56\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);
