/* Not matching yet: BYTES 2/164 (tools/try_func.py func_00147C30 --diff). Not part of the build. */
/* cflags: -fno-opt-stack */
#include "common.h"

extern void func_00147810(s32);
extern void func_00147B00(void *, s32, s32);
extern void func_00147B68(void);
extern void func_001481C0(s32, s32, s32);

extern s32 D_0016F750[];
extern s32 D_0016F810[];
extern f32 *D_0016F820[];
extern s32 D_0019FA40[];
extern s32 D_0019FF50[];
extern s32 D_001A0000[];
extern s32 D_001A0004[];

// In state 4, run the one-time setup (once per D_0016F810), then call func_001481C0 with arg0->f1C's fields 8 and 4.
s32 func_00147C30(u8 *arg0) {
    s32 *t;

    if (D_0016F750[0] == 4) {
        func_00147810(D_0016F810[0]);
        func_00147B00(D_0019FA40, 0x70003210, D_001A0000[0]);
        func_001481C0((s32)D_0016F820[0], (s32)D_0019FF50, D_001A0004[0]);
        func_00147B68();
        D_0016F810[0] = 1;
    }
    t = *(s32 **)(arg0 + 0x1C);
    func_001481C0(t[2], t[1], 0x3210);
    return 0;
}
