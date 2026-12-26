#include "asm_func.h"

/* Subtract one time step from the float timer at $4 and return 0.
 * If the timer is at or below the step, clear it and return -2 for
 * a positive timer or -1 for an already expired timer.
 * The step is D_0021DE8C, set by func_004795A8 and read by func_0048B280.
 * PAL has no compiler prologue. SN GCC does not use $1 for the shifted
 * float bits or emit trapping sub in the return delay slot and addi
 * on the running path. OpenRAC/rac3-decomp explicitly identifies the
 * PAL twin func_L01_0040E050 in src/levels/shared/L01_0040E020.c as
 * hand-written assembly. */
ASM_FUNC(func_00453DB8,
    "    .set nomacro\n"
    "    lwc1 $f2, D_0021DE8C\n"
    "    .set macro\n"
    "    lwc1 $f1, 0($4)\n"
    "    c.le.s $f1, $f2\n"
    "    mfc1 $1, $f1\n"
    "    bc1f .Ltimer_running\n"
    "    nop\n"
    "    dsll32 $1, $1, 0\n"
    "    sw $0, 0($4)\n"
    "    slti $2, $1, 1\n"
    "    addiu $1, $0, 2\n"
    "    jr $31\n"
    "    sub $2, $2, $1\n"
    ".Ltimer_running:\n"
    "    sub.s $f1, $f1, $f2\n"
    "    addi $2, $0, 0\n"
    "    jr $31\n"
    "    swc1 $f1, 0($4)\n"
);
