#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Rec24;

typedef struct {
    s32 unk0;
    s32 unk4;
} Obj;

typedef struct {
    s32 unk0;
    s32 unk4;
    Obj *unk8;
    s32 unkC;
    s32 unk10;
    s32 unk14;
} Slot;

typedef struct {
    u8 pad0[0xC];
    s32 unkC;
} Info;

typedef struct {
    u8 pad0[0x34];
    Slot *unk34;
    u8 pad38[0x18];
    s32 unk50;
    s32 unk54;
} Sub;

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 pad8[0x4C0];
    Sub unk4C8;
    u8 pad[0x534 - 0x4C8 - 0x58];
} Player;

extern const char *func_0045E850(s32);
extern s32 func_0046BBF0(s32, s32);
extern s32 func_0046BC78(s32, s32);
extern void func_00498618(char *, s32, s32);
extern void func_004999D0(void *);
extern s32 func_004A2798(s32 *, s32);
extern s32 func_004FD040(Rec24 *dst, s32 a, s32 b, s32 force);
extern s32 func_00506000(s32, s32);
extern s32 func_005062D0(u32, const char *);
extern s32 func_005063C0(s32, u32);
extern s32 func_00506590(s32, u32);
extern s32 func_00506BB8(void);
extern Info *func_0054BF00(s32 arg0);
extern s32 func_0054C070(s32 arg0, s32 arg1);
extern s32 func_0054C0E0(s32 group);

extern s32 D_0021F9C0[2];
extern s32 D_0021F9D0;
extern s32 D_00221920;
extern char D_0030A690[];
extern char D_0030A6C0[];
extern Player D_0030A6F0[];

static inline Slot *current_slot(Sub *sub)
{
    if (sub->unk54 < 0) {
        return NULL;
    }
    return &sub->unk34[sub->unk54];
}

// If the current player's list has entries and its selected slot holds an object, sets the texts and
// visibility of UI elements 0x30, 0x28, 0x20, 0x31, 0x32 and of the two ids in D_0021F9C0 from that object;
// always sets bit 4 and clears bit 1 of the player's unk4.
void func_004BDF28(void) {
    Rec24 buf[2];
    Player *p;
    Sub *sub;
    Obj *obj;
    s32 ctx;
    s32 *ids;
    Info *rec;
    s32 id;
    s32 a;
    s32 b;
    s32 n;
    s32 i;

    p = &D_0030A6F0[func_00506BB8()];
    sub = &p->unk4C8;
    if (sub->unk50 > 0) {
        obj = current_slot(sub)->unk8;
        if (obj != NULL) {
            ctx = func_0054C0E0(D_0021F9D0);
            rec = func_0054BF00(func_0054C070(ctx, obj->unk4));
            func_005062D0(func_004A2798(&D_00221920, 0x30), func_0045E850(rec->unkC));
            func_00506000(func_004A2798(&D_00221920, 0x30), 1);
            a = func_0046BBF0(ctx, obj->unk4);
            b = func_0046BC78(ctx, obj->unk4);
            func_00498618(D_0030A690, a, 0);
            func_00498618(D_0030A6C0, b, 0);
            func_005062D0(func_004A2798(&D_00221920, 0x28), D_0030A690);
            func_005062D0(func_004A2798(&D_00221920, 0x20), D_0030A6C0);
            id = func_004A2798(&D_00221920, 0x31);
            func_005062D0(id, func_0045E850(0x300F));
            id = func_004A2798(&D_00221920, 0x32);
            func_005062D0(id, func_0045E850(0x3010));
            func_00506000(func_004A2798(&D_00221920, 0x28), 1);
            func_00506000(func_004A2798(&D_00221920, 0x20), 1);
            n = func_004FD040(buf, ctx, obj->unk4, 0);
            ids = D_0021F9C0;
            for (i = 0; i < 2; i++) {
                func_004999D0(&buf[i]);
                func_00506000(func_004A2798(&D_00221920, *ids), i < n);
                func_00506590(func_004A2798(&D_00221920, *ids), buf[i].unk8);
                func_005063C0(func_004A2798(&D_00221920, *ids++), buf[i].unkC);
            }
        }
    }
    p->unk4 = (p->unk4 | 4) & ~1;
}
