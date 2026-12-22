#include "common.h"
#include "vu0.h"

/* Partial object layout used by the object data accessors. */
typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0xAC - 0x36];
    u32 *data;
} Object;

s32 func_0047BBD8(Object *object);

typedef struct {
    u8 pad00[0xBC];
    s16 classId;
    u8 padBE[0x42];
} MobyClassView;

typedef int u128 __attribute__((mode(TI)));

extern u8 *D_00222720;
typedef struct { u8 pad0[0x17C]; u8 *palette; } Effects;
extern Effects D_00295398;
extern s32 D_L08_00223350;
extern f32 func_004725D8(f32, f32);
extern f32 func_00453B10(f32, f32);
extern u128 func_004FE850(void *, f32, f32, f32);
extern u8 *func_L01_005D2148(u128 *, u128 *, f32, f32, f32, f32, s32, s32, s32, s32, s32);
extern s32 func_004E2118(s32, s32, void *, u8 *, s32);

/* Spray 45 effects from a record chosen by the object's data, then submit the object. */
void func_L08_003E7578(Object *object)
{
    void *data;
    s32 index;
    u8 *slot;
    s32 i;
    f32 speed;
    f32 scale;
    f32 angleA;
    f32 angleB;
    u128 direction;
    u8 *spawn;

    data = object->data;
    index = *(s32 *)((u8 *)data + 0x18);
    if (index == -1) {
        return;
    }
    slot = D_00222720 + (index << 7);
    for (i = 0x2C; i >= 0; i--) {
        angleA = func_00453B10(*(f32 *)(slot + 0x78), func_004725D8(-30.0f, 30.0f) * 0.017453292f);
        angleB = func_00453B10(*(f32 *)(slot + 0x74), func_004725D8(-10.0f, 45.0f) * 0.017453292f);
        scale = 1.0f;
        speed = 0.0166666675f;
        direction = func_004FE850(&D_L08_00223350, func_004725D8(2.0f, 7.0f) * speed, angleA, angleB);
        spawn = func_L01_005D2148((u128 *)(slot + 0x30), &direction, 0.025f, scale, 0.6f, scale,
            (s32)func_004725D8(15.0f, 45.0f), 0x7F0050FF, 0x500050FF, 5, 0);
        if (spawn != 0) {
            spawn[2] = *D_00295398.palette;
        }
    }
    func_004E2118(1, 4, object, slot + 0x30, ((MobyClassView *)object)->classId);
}
