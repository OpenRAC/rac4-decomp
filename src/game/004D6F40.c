#include "common.h"

extern s32 func_0045E038(s32);

/* Maps a request code to a parameter for func_0045E038 and returns its result; unknown codes return the first result. */
s32 func_004D6F40(s32 arg0) {
    s32 var_a0;
    s32 var_v1;

    var_v1 = func_0045E038(-1);
    switch (arg0) {
    case 0x2051: var_a0 = 0x320C; break;
    case 0x2695: var_a0 = 0x320D; break;
    case 0x26E0: var_a0 = 0x320E; break;
    case 0x2473: var_a0 = -1; break;
    case 0x2130: var_a0 = 0x3211; break;
    case 0x26CF: var_a0 = 0x3212; break;
    case 0x26D1: var_a0 = 0x3213; break;
    case 0x26D4: var_a0 = 0x3214; break;
    case 0x26D7: var_a0 = 0x3215; break;
    case 0x246D: var_a0 = 0x3629; break;
    case 0x20A1: var_a0 = 0x3216; break;
    case 0x26E1: var_a0 = 0x3217; break;
    case 0x2468: var_a0 = 0x362A; break;
    case 0x20F6: var_a0 = 0x32B9; break;
    case 0x2463: var_a0 = 0x362B; break;
    case 0x242C: var_a0 = 0x320F; break;
    case 0x23FF: var_a0 = 0x3210; break;
    case 0x099C: var_a0 = 0x32BB; break;
    case 0x243F: var_a0 = 0x32BD; break;
    case 0x24D3: var_a0 = 0x32B8; break;
    case 0x2570: var_a0 = 0x3220; break;
    case 0x20C4: var_a0 = 0x321F; break;
    case 0x24F9: var_a0 = 0x32BC; break;
    case 0x2722: var_a0 = 0x32B7; break;
    case 0x2039: var_a0 = 0x321D; break;
    case 0x205C: var_a0 = 0x321E; break;
    case 0x2008: var_a0 = 0x3219; break;
    case 0x2730: var_a0 = 0x321B; break;
    case 0x2731:
    default:
        goto out;
    }
    var_v1 = func_0045E038(var_a0);
out:
    return var_v1;
}
