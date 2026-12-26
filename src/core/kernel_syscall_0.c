#include "common.h"
#include "asm_func.h"

/* System call 0, handwritten: the service number goes in $3 and syscall traps with no frame,
 * which SN GCC cannot emit from C. */
ASM_FUNC(func_00126780,
    "    addiu $3, $0, 0\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);
