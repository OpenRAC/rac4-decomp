/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

/* Calls the VM host callback with resolved register arguments; with op 1 it counts a use on the
   current node around the call. Returns 2 without a callback. */
/* calls a stored callback with resolved register arguments, counting a use around the call */
s32 script_vm_op_call_host(u8 *vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    s64 arg2, arg3, arg1;
    s32 callback;
    s32 idx, res;
    s32 flag;
    u8 *node = 0;

    callback = *(s32 *)(vm + 0xC8);
    if (callback == 0) return 2;
    if (operand1 & 0x80) arg1 = *(s64 *)(vm + 0x48 + ((operand1 & 0xF) << 3)); else arg1 = operand1;
    if (operand2 & 0x80) arg2 = *(s64 *)(vm + 0x48 + ((operand2 & 0xF) << 3)); else arg2 = operand2;
    if (operand3 & 0x80) arg3 = *(s64 *)(vm + 0x48 + ((operand3 & 0xF) << 3)); else arg3 = operand3;
    idx = *(s32 *)(vm + 0xD0);
    if (idx < 0) *(s32 *)(vm + 0xD8) = 0;
    else *(s32 *)(vm + 0xD8) = *(s32 *)(vm + 0x10) + idx * 0x28;
    flag = op == 1;
    if (flag) {
        node = *(u8 **)(vm + 0xD8);
        if (*(s64 *)node == 0) return 3;
        *(s32 *)(node + 8) = *(s32 *)(node + 8) + 1;
        *(s64 *)node = *(s64 *)node - 1;
        callback = *(s32 *)(vm + 0xC8);
    }
    res = ((s32 (*)(u8 *, s32, u8 *, s64, s64, s64))callback)(vm, *(s32 *)(vm + 0xCC), vm + 0x48, arg1, arg2, arg3);
    if (flag) {
        *(s64 *)node = *(s64 *)node + 1;
        *(s32 *)(node + 8) = *(s32 *)(node + 8) - 1;
    }
    return res;
}
