#include "common.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

extern void *func_L00_005DD000(s32, s32);

/* Spawns a class 0x1B79 projectile for an owner with a start position, velocity, two colors,
   damage, size and one more float, and returns it, or 0 when none is free. */
void *node_turret_bolt_spawn(void *owner, u128 position, u128 velocity, s32 color, s32 glow_color, f32 damage, f32 scale, f32 fparg2) {
    void *bolt;
    void *pvars;

    bolt = func_L00_005DD000(0x1B79, 0x80);
    if (bolt != NULL) {
        *(u8 *)((u8 *)bolt + 0x30) = 0xFF;
        *(s16 *)((u8 *)bolt + 0x32) = 0xFF;
        *(u8 *)((u8 *)bolt + 0x31) = 1;
        *(u8 *)((u8 *)bolt + 0x20) = 0;
        *(void **)((u8 *)bolt + 0xB8) = owner;
        pvars = *(void **)((u8 *)bolt + 0xAC);
        *(s64 *)((u8 *)bolt + 0x38) = *(s64 *)((u8 *)owner + 0x38);
        *(u128 *)((u8 *)bolt + 0x10) = *(u128 *)pvars;
        *(f32 *)((u8 *)pvars + 0x4C) = fparg2;
        *(u128 *)pvars = position;
        *(u128 *)((u8 *)pvars + 0x20) = velocity;
        *(f32 *)((u8 *)pvars + 0x3C) = damage;
        *(s32 *)((u8 *)pvars + 0x44) = color;
        *(s32 *)((u8 *)pvars + 0x48) = glow_color;
        *(s32 *)((u8 *)pvars + 0x38) = 0;
        *(s32 *)((u8 *)pvars + 0x34) = 0;
        *(f32 *)((u8 *)bolt + 0x70) = scale;
    }
    return bolt;
}
