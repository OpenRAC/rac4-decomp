/* Not matching yet. BYTES 6/464 (6 words differ).
 * Differing instruction offsets include 0x58, 0x5C, 0x68, 0x6C and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_004A7648 nonmatching/pal/game/func_004A7648.c --diff
 */
#include "common.h"

typedef struct {
    s32 unk0;
    u8 pad4[0x14];
    s8 unk18;
    u8 pad19[3];
    f32 unk1C;
    s8 unk20;
    u8 pad21[0xF];
    s32 unk30;
    f32 unk34;
    u8 pad38[0x38];
    s32 unk70;
    u8 pad74[4];
    s32 unk78;
    f32 unk7C;
    s32 unk80;
    u8 pad84[4];
    s32 unk88;
    u8 pad8C[8];
    s32 unk94;
    s32 unk98;
    f32 unk9C;
    u8 padA0[0x14];
    s8 unkB4;
    u8 padB5[3];
} Type308108;

extern s32 func_00497848(s32 arg0);
extern s32 func_00498E58(s32 arg0);
extern s32 func_004A2798(s32 *arg0, s32 arg1);
extern void func_004AA708(void);
extern s32 func_00506590(s32 handle, u32 resource);
extern s32 func_00506BB8(void);
extern u8 *func_00511CC0(s32 arg0);
extern s32 func_0054A308(s32 arg0, s32 arg1);

extern s32 D_0021EE54;
extern s32 D_00221750;
extern Type308108 D_00308208[];

void func_004A7648(void) {
    s32 id;
    Type308108 *p;
    u8 *obj;
    s32 flag;
    s8 flag2;
    s32 i;

    flag = 0;
    id = func_00506BB8();
    p = &D_00308208[id];
    obj = func_00511CC0(id);
    p->unk7C = 905.3902f;
    p->unk80 = 4;
    p->unk70 = -1;
    p->unk78 = -1;
    p->unk94 = -1;
    p->unk88 = 0;
    p->unk30 = 0;
    p->unk9C = func_00497848(id);
    p->unk1C = 0.0f;
    p->unkB4 = 0;
    p->unk20 = 0;
    if (p->unk9C == p->unk1C || func_00498E58(id) != 1) {
        flag = 1;
    }
    p->unk0 = 0;
    p->unk34 = flag;
    flag2 = 0;
    if (D_0021EE54 != 1 && (func_0054A308(*(s32 *)(obj + 0x26E4), 10) != 0 ||
            func_0054A308(*(s32 *)(obj + 0x26E4), 9) != 0)) {
        flag2 = 1;
    }
    p->unk18 = flag2;
    func_004AA708();
    i = 0;
    func_00506590(func_004A2798(&D_00221750, 0x34), 0x7581);
    do {
        func_00506590(func_004A2798(&D_00221750, i + 0x28), 0x7581);
        i++;
    } while (i < 2);
    i = 0;
    do {
        func_00506590(func_004A2798(&D_00221750, i + 0x18), 0x7581);
        i++;
    } while (i < 9);
    D_00308208[id].unk98 = 0x3FF;
}
