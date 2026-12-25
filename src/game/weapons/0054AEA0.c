/* cflags: -mno-split-addresses */
#include "common.h"

typedef struct {
    u8 f0;
} Type1;

extern void *func_00510C58(u32 id);
extern s32 D_00220B98[];
extern s32 D_21DB4C[];

/* When the object's linked record is live, look up the keyed owner and copy its +0x2EF0 into +0x1848. */
void func_0054AEA0(u8 *arg0) {
    Type1 ok;
    u32 id;
    void *r;

    ok.f0 = 0;
    if (arg0 != 0 && *(s32 *)(arg0 + 0x25CC) != 0x9B && *(u8 **)(arg0 + 0x2F28) != 0) {
        ok.f0 = *(s32 *)(*(u8 **)(arg0 + 0x2F28) + 4) != 0;
    }
    if (ok.f0 == 0) {
        return;
    }
    if (*(u8 *)(arg0 + 0x266D) != 0) {
        return;
    }
    id = *(u32 *)(*(u8 **)(*(u8 **)(arg0 + 0x2F28) + 4) + 0x50) ^ D_21DB4C[0];
    if (id == D_00220B98[0]) {
        return;
    }
    r = func_00510C58(id);
    if (r == 0) {
        return;
    }
    *(s32 *)(arg0 + 0x1848) = *(s32 *)((u8 *)r + 0x2EF0);
}
