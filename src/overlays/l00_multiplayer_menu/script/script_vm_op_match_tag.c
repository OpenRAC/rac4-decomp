/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct {
    long f0;
    s32 f8;
} Type1;
typedef struct {
    u8 _p0[0x10];
    u8 *f10;
    u8 _p14[0x48 - 0x14];
    long f48[16];
    s32 fC8;
    s32 fCC;
    s32 fD0;
    s32 fD4;
    Type1 *fD8;
} ScriptVm;
typedef struct {
    long f0;
    long f8;
    u32 f10;
    u8 f14;
    u8 _p15[3];
} ScriptNode;
static __inline__ s32 low6(u8 b) { return b & 0x3F; }

/* Script instruction that tests the current node class, tag and flags (or a set of tags). With
   bit 3 of op it stores the mismatch mask in register 0, else returns 3 on a mismatch. */
s32 script_vm_op_match_tag(ScriptVm *vm, s32 op, s32 operand1, s32 operand2, s32 operand3) {
    ScriptNode *node;
    long value1, value2, value3;
    s32 mismatch;

    if (vm->fD0 < 0) {
        return 2;
    }
    node = (ScriptNode *)(vm->f10 + vm->fD0 * 0x28);
    value1 = (operand1 & 0x80) ? *(vm->f48 + (operand1 & 0xF)) : operand1;
    value2 = (operand2 & 0x80) ? *(vm->f48 + (operand2 & 0xF)) : operand2;
    value3 = (operand3 & 0x80) ? *(vm->f48 + (operand3 & 0xF)) : operand3;
    if (!(op & 4)) {
        mismatch = 0;
        if (((op & 3) << 6) != (node->f14 & 0xC0)) {
            mismatch = 1;
        }
        if (value1 != node->f10) {
            mismatch |= 2;
        }
        if ((low6(node->f14) & value3) != value2) {
            mismatch |= 4;
        }
    } else {
        value3 = 1 << node->f10;
        mismatch = value1 != (node->f14 & 0xC0);
        if ((value3 & value2) != value3) {
            mismatch |= 2;
        }
    }
    if (op & 8) {
        vm->f48[0] = mismatch;
        return 0;
    }
    return mismatch ? 3 : 0;
}
