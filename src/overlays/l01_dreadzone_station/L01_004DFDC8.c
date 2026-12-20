/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"

#include "vu0.h"

typedef struct {
    u8 pad[0x18];
    u8 *entry;
} CollContext;

extern void func_L00_0056F648(vu0_q, s32, s32, s32, s32, s32, s32, s32,
    f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, vu0_q);
extern s32 func_L00_005A38F8(vu0_q *, vu0_q *, s32, u8 *, s32);
extern void func_L00_005B0038(void *, void *, s32);
extern u8 *func_L00_005DD000(s32, s32);
extern void func_L00_005DD4A0(void *);
extern void func_L00_006800F8(s32);
extern void func_L00_00680248(void);
extern void func_L01_00591BD8(u8 *, s32, s32);
extern void func_L01_00592CD0(void *, void *, s32, f32);
extern void func_L01_004E0228(void);

extern s32 D_0021DDB8;
extern u8 D_222A9C[4];
extern s32 D_222B50[2];
extern CollContext D_242340;

static __inline__ s32 func_L01_004DFDC8_check(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

/* Advance the projectile and replace it with an impact effect on collision. */
void func_L01_004DFDC8(u8 *object)
{
    vu0_q previous;
    vu0_q result[3];
    u8 *data = *(u8 **)(object + 0xAC);
    s32 age = *(s32 *)(data + 0x2C) + 1;
    vu0_q *position;
    vu0_q *start;
    vu0_q *output;
    u8 *target;
    s32 hit;
    vu0_q old;
    vu0_q next;
    s32 phase;

    *(s32 *)(data + 0x2C) = age;
    if (age >= 301) {
        func_L00_005DD4A0(object);
        return;
    }
    old = *(vu0_q *)(object + 0x10);
    phase = ((s32)object >> 8) & 3;
    previous = old;
    __asm__("vadd.xyz %0, %0, %1" : "=j"(next)
            : "j"(old), "0"(*(vu0_q *)(data + 0x10)));
    *(vu0_q *)(object + 0x10) = next;

    if ((D_0021DDB8 & 3) == phase) {
        u8 *child = func_L00_005DD000(0x2707, 0x80);
        vu0_q position = *(vu0_q *)(object + 0x10);
        u8 *child_data;
        child[0x30] = 0xFF;
        *(vu0_q *)(child + 0x10) = position;
        child_data = *(u8 **)(child + 0xAC);
        *(s32 *)(child_data + 4) = (s32)*(f32 *)(data + 0x24);
        if (*(s32 *)(data + 0x30) == 0) {
            *(s32 *)(data + 0x30) = 1;
            child[0x67] = 1;
        }
    }

    func_L01_00592CD0(result, object, 0x801, *(f32 *)(data + 0x24));
    position = (vu0_q *)(object + 0x10);
    start = &previous;
    output = result;
    target = *(u8 **)(object + 0xB8);
    func_L00_006800F8(-1);
    hit = func_L00_005A38F8(start, position, 0x1000, target, (s32)output);
    if (hit) {
        if (func_L01_004DFDC8_check(&D_242340)) {
            u8 *entry = D_242340.entry;
            if ((u8)(entry[0x20] ^ 3) == 0)
                func_L01_00591BD8(entry, 4, -1);
        }
    }
    func_L00_00680248();
    if (hit) {
        func_L00_0056F648(*(vu0_q *)(object + 0x10), 0, 0, 5, 0, 5, 5, 0, 1.5f, 0.0f, 0.0f, 0.0f,
            0, 0, 0, 0, 0, 0, 0, 0, 0x80804020, 0x80804020, 0x407FFF, 0x20FF,
            0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0, 0, 0, *(vu0_q *)D_222B50);
        func_L00_005DD4A0(object);
    } else {
        func_L00_005B0038(D_222A9C, func_L01_004E0228, (s32)object);
    }
}