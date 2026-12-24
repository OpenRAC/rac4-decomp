#include "common.h"
#include "asm_func.h"

/* Take the frame time off the timer in seconds at $4. Returns 0 while it runs, -1 when it runs out, -2 if it had
 * already run out, and leaves it at 0.
 * Hand-written: it uses trapping addi and sub, which SN GCC never emits, and $1 as a working register.
 * rac3's func_L01_0040E050 is the same routine and is assembly there (levels/shared/gameplay/
 * fast_subtract_rotations_cf.c). */
ASM_FUNC(func_004535A0,
    "    lwc1 $f2, -0x7B7B($28)\n"
    "    lwc1 $f1, 0x0($4)\n"
    "    c.le.s $f1, $f2\n"
    "    mfc1 $1, $f1\n"
    "    bc1f .L004535A0_running\n"
    "    nop\n"
    "    dsll32 $1, $1, 0\n"
    "    sw $0, 0x0($4)\n"
    "    slti $2, $1, 0x1\n"
    "    addiu $1, $0, 0x2\n"
    "    jr $31\n"
    "    sub $2, $2, $1\n"
    ".L004535A0_running:\n"
    "    sub.s $f1, $f1, $f2\n"
    "    addi $2, $0, 0x0\n"
    "    jr $31\n"
    "    swc1 $f1, 0x0($4)\n"
);
