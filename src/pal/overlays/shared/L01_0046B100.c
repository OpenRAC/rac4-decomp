#include "common.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u128 pos;
    u128 rot;
} MsgSpawn;

typedef struct {
    f32 x;
    f32 y;
    u8 pad8[4];
    s32 c;
} MsgMove;

typedef struct {
    u8 pad0[0x10];
    u128 pos;
    u8 pad20[0x14];
    u16 flags;
    u8 pad36[0xBA];
    u128 rot;
} Moby;

typedef struct {
    u8 pad0[0x9C];
    s32 x9C;
    u8 padA0[0x400];
    u128 x4A0;
    u8 pad4B0[0x55];
    u8 x505;
} VarsT;

extern void func_L01_0046A130(Moby *);
extern void func_L01_0046AA98(Moby *);
extern void func_L01_005B00B8(Moby *, f32, f32);
extern s32 func_00481900(Moby *, s32, void *, s32, s32, s32, f32);
extern void func_00474368(Moby *, s32, s32);
extern void func_L01_005B4F98(Moby *, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_0046AEE0();

void func_L01_0046B100(Moby *moby, s32 msg, void *data) {
    VarsT *v = *(VarsT **)((u8 *)moby + 0xAC);

    func_L01_0046A130(moby);
    switch (msg) {
    case 1:
        if (((u8 *)data)[0xC] != 0) {
            func_L01_0046AA98(moby);
        }
        func_L01_005B00B8(moby, ((MsgMove *)data)->x * 0.020000001f, ((MsgMove *)data)->y * 0.020000001f);
        func_00481900(moby, 0xD, func_L01_0046AEE0, 0, 0, 0, 8.5f);
        func_00474368(moby, 1, 1);
        break;
    case 0:
        func_L01_005B00B8(moby, ((MsgMove *)data)->x * 0.020000001f, ((MsgMove *)data)->y * 0.020000001f);
        func_00481900(moby, 0xD, func_L01_0046AEE0, 0, 0, 0, 8.5f);
        v->x9C = ((MsgMove *)data)->c;
        func_00474368(moby, 1, 1);
        break;
    case 2:
        v->x4A0 = ((MsgSpawn *)data)->pos;
        func_00474368(moby, 0xA, 4);
        break;
    case 5:
        moby->pos = ((MsgSpawn *)data)->pos;
        moby->rot = ((MsgSpawn *)data)->rot;
        moby->flags = (moby->flags & 0xFF7F) | 0x800;
        v->x505 = 1;
        func_L01_005B4F98(moby, 0x1A, 7, 4, -1, 0xFFFF, 0xFFFF, -1, -1);
        func_00474368(moby, 2, -1);
        break;
    }
}
