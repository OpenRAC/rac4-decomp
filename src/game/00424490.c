#include "common.h"

typedef struct {
    u8 pad0[8];
    u8 active;
    u8 pad9[3];
    s32 value;
    u8 pad10[0x2B0];
} Record424490;

typedef struct {
    u8 pad0[0x6C];
    f32 scale;
    u8 pad70[0xC];
    void *data;
    u8 style[8];
    s32 state;
    u8 pad8C[4];
    Record424490 *slots[3];
    u8 pad9C[0x88];
    s32 count;
    u8 pad128[0x18];
    Record424490 records[3];
} State424490;

typedef struct {
    u8 pad0[0xAC];
    State424490 *state;
} Object424490;

extern u8 D_00221288;
extern u8 D_003CFC88[];
extern void func_00452A98(void *, void *, s32, u32, u32, u32, u32);
extern void func_004526E0(void *, void *, void *, s32);
extern void func_00424378(Object424490 *, f32);

void func_00424490(Object424490 *obj) {
    State424490 *s = obj->state;
    s32 i;

    s->scale = 0.1f;
    s->count = 3;
    for (i = 0; i < 3; i++) {
        s->slots[i] = &s->records[i];
        s->slots[i]->active = 0;
        s->slots[i]->value = 0;
    }
    func_00452A98(&D_00221288, s->style, 11, 0x7F7F7F7F, 0x7F7F2000, 0x7F5F3F3F, 0x7F4F1000);
    s->state = 0;
    s->data = D_003CFC88;
    func_004526E0(&D_00221288, s->style, s->data, 1);
    func_00424378(obj, s->scale);
}
