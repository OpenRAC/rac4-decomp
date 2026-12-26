/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct ScriptNode {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
} ScriptNode;

typedef struct ScriptVm {
    char _p0[0xD8];
    ScriptNode *fD8;
} ScriptVm;

extern void crypto_attrs_set(s32 arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6);
extern s32 crypto_attrs_find(s32, s32, s32, s32, void *, s32);
extern void ber_node_set(ScriptNode *arg0, s32 arg1, s32 arg2, s32 arg3, s64 arg4, s32 arg5, s32 arg6);

/* Host callback for the script VM: fetches a random method value or attribute for operand codes
   below 0x20 and 0x40 to 0x44, storing it in the current node or the register. Returns 0, 1 on
   failure or 2 for an unknown code. */
s32 script_query_node(ScriptVm *vm, s32 source, s64 *reg, s64 code, s64 key, s64 index) {
    ScriptNode *attr;

    if (code < 0x20) {
        if (crypto_attrs_find(source, key, index, 0, &attr, 0) != 0) {
            return 1;
        }
        ber_node_set(vm->fD8, 0, code, attr->fC, attr->f10, 0, 0);
    } else if (code == 0x41) {
        if (crypto_attrs_find(source, key, index, 0, &attr, 0) != 0) {
            return 1;
        }
        ber_node_set(vm->fD8, 0, attr->f8, attr->fC, attr->f10, 0, 0);
    } else if (code == 0x44) {
        if (crypto_attrs_find(source, key, index, 0, &attr, 0) != 0) {
            return 1;
        }
        *reg = attr->f10;
    } else if (code == 0x42) {
        crypto_attrs_set(source, key, index, vm->fD8->f10, vm->fD8->f8, vm->fD8->f0, 0x10);
    } else if (code == 0x43) {
        crypto_attrs_set(source, key, index, 2, 0, *reg, 0x10);
    } else if (code == 0x40) {
        crypto_attrs_find(source, key, index, 0, &attr, 0);
        *reg = attr != 0;
        return 0;
    } else {
        return 2;
    }
    return 0;
}
