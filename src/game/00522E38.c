/* cflags: @divpad */
#include "common.h"

typedef struct {
    u16 value, pad;
} Frame;

typedef struct {
    u8 pad0[0x11];
    u8 f11;
    u8 f12;
    u8 pad13[0x20 - 0x13];
    Frame frames[1];
} Seq;

typedef struct {
    u8 pad0[0x48];
    Seq *seqs[1];
} Class;

typedef struct Node {
    Seq *f0;
    f32 f4;
    f32 f8;
    u16 fC;
    u8 padE[2];
    struct Node *next;
    u8 f14;
    u8 f15;
    u8 f16;
    u8 f17;
    f32 f18;
    f32 f1C;
} Node;

typedef struct {
    u8 pad0[0x24];
    Class *cls;
    u8 pad28[0x36 - 0x28];
    u16 f36;
    u8 pad38[0x40 - 0x38];
    Seq *f40;
    f32 f44;
    f32 f48;
    u16 f4C;
    u8 pad4E[2];
    Node *f50;
    u8 f54;
    u8 f55;
    u8 pad56[0x6C - 0x56];
    u8 f6C;
    u8 f6D;
} Anim;

extern void *func_0046EFE0(u8 *object);
extern void func_0047BF48(u8 *arg0, s32 arg1, u16 arg2);
extern void func_005168E0(u8 *arg0);
extern void func_00522D00(u8 *arg0, s32 arg1, s32 arg2, f32 arg3);
extern s32 func_00523090(u8 *arg0, s32 arg1);
extern s32 D_00220CF8[2];

/* Switches the object's animation to sequence arg1 at frame arg2, blending over `time` frames. */
void func_00522E38(u8 *arg0, s32 arg1, s32 arg2, f32 time, s32 arg3)
{
    Anim *anim;
    Node *node;
    Seq *seq;

    if (time < 0.0f) {
        time = D_00220CF8[*(s32 *)(arg0 + 0x650)];
    }
    anim = *(Anim **)(arg0 + 0x2EF0);
    node = func_0046EFE0((u8 *)anim);
    if (node != NULL) {
        node->next = anim->f50;
        anim->f50 = node;
        node->f0 = anim->f40;
        node->f4 = anim->f44;
        node->f8 = 0.0f;
        node->fC = anim->f4C;
        node->f14 = anim->f54;
        node->f15 = anim->f55;
        node->f1C = 1.0f / time;
        node->f16 = 0xFF;
        node->f18 = 1.0f - node->f1C;
        node->f17 = 0xFF;
    }
    anim->f54 = arg1;
    seq = anim->cls->seqs[arg1];
    anim->f44 = arg2;
    anim->f40 = seq;
    anim->f48 = 1.0f;
    anim->f4C = *(u16 *)(arg2 * 4 + (u32)seq + 0x20);
    *(f32 *)(arg0 + 0x640) = 1.0f;
    *(s32 *)(arg0 + 0x644) = (s16)anim->f4C;
    if (func_00523090(arg0, arg1) == 0) {
        (*(Anim **)(arg0 + 0x2EF0))->f55 |= 0x10;
        *(s32 *)(arg0 + 0x648) |= 0x10;
    } else {
        (*(Anim **)(arg0 + 0x2EF0))->f55 &= ~0x10;
        *(s32 *)(arg0 + 0x648) &= ~0x10;
    }
    if (arg2 >= 1 && arg2 < 12 && !(arg3 & 8)) {
        func_0047BF48((u8 *)anim, arg1, arg2);
    }
    anim->f6D = anim->cls->seqs[arg1]->f11;
    anim->f6C = anim->cls->seqs[arg1]->f12;
    if (arg3 & 0x10) {
        anim->f36 |= 4;
    } else {
        anim->f36 &= ~4;
    }
    if (*(s16 *)(arg0 + 0x2E2C) == 0) {
        func_00522D00(arg0, arg1, arg2, time);
    }
    if (arg0[0x2658] == 0 && arg1 != *(s32 *)(arg0 + 0x2DD4)) {
        func_005168E0(arg0);
    }
}
