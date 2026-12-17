#include "common.h"

typedef struct Info {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    s32 f10;
    u8 f14[0xC];
} Info;

typedef struct Slot {
    s32 id;
    u8 *object;
    s32 f8;
    s32 start;
    s32 held;
    s32 f14;
} Slot;

typedef struct Type3 {
    u8 pad[0x28];
    s32 f28;
} Type3;

extern s32 func_0047D4E8(void);
extern void func_004E1C00(s32, s32, s32, s32, s32);
extern Info D_003D8500[];
extern Slot D_003D86A0[];
extern s32 D_0021DDB8[1];
extern Type3 *D_00242C00[];
extern u8 D_00245DDB[];

typedef struct {
    u8 pad00[8];
    s16 id;
    s32 value;
} Request;

typedef struct Tint Tint;
extern Request *func_0047C018(u8 *);
extern void func_00476F88(u8 *, s32, s32, Tint *);

/* Select a free or expired slot for an object, or replace the oldest entry. */
void func_0047D038(u8 *object, s32 arg)
{
    u8 *state = (u8 *)func_0047D4E8();
    Request *request;
    Slot *found;
    s32 i, index;

    if (state[1])
        return;
    request = func_0047C018(object);
    if (!request)
        return;
    found = 0;
    for (i = 0; i < 8; i++) {
        Slot *slot = &D_003D86A0[i];
        s32 duration = D_003D8500[D_003D86A0[i].id].duration;
        if ((D_003D86A0[i].held == 0 && duration > 0 &&
             D_0021DDB8[0] - D_003D86A0[i].start >= duration) ||
            D_0021DDB8[0] < D_003D86A0[i].start) {
            slot->object = 0;
            slot->id = 0;
            slot->f8 = -1;
            slot->held = 0;
            slot->start = 0;
            slot->f14 = -1;
        }
        if (D_003D86A0[i].id == 0) {
            found = &D_003D86A0[i];
        } else {
            if (D_003D86A0[i].id == request->id && D_003D8500[D_003D86A0[i].id].shared &&
                D_003D86A0[i].object == object) {
                return;
            }
            if (found == 0) {
                found = &D_003D86A0[i];
            } else if (found->id != 0 && D_003D86A0[i].start < found->start) {
                found = &D_003D86A0[i];
            }
        }
    }
    found->id = request->id;
    found->f8 = arg;
    found->object = object;
    found->start = D_0021DDB8[0];
    found->held = 0;
    found->f14 = request->value;
    func_00476F88(object, 2, D_003D8500[found->id].f4, 0);
    index = D_003D8500[found->id].f10;
    if (index >= 0)
        func_004E1C00(D_00242C00[D_00245DDB[0]]->f28 + index * 32, 0, 0, 0, 0x400);
}
