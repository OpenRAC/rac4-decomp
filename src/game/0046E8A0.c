#include "common.h"
#include "asm_func.h"

/* Stop with a trap if it is ever reached; without the trap handler's help it goes on into func_0046E8A8, the
 * routine behind it, which takes the same arguments.
 * Hand-written: a function whose only instruction is `teq $0, $0`, with no return. SN GCC gives every function a
 * return, and the routines round it mark the paths they never expect with the same word (func_00469C40,
 * func_00470260, func_00470338). func_0046E8A8 behind it is hand-written too. func_0046EBD0 calls it. */
ASM_FUNC(func_0046E8A0,
    "    teq $0, $0\n"
);
