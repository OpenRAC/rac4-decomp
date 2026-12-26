/* cflags: @divpad */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    f32 lo;
    f32 hi;
} Range;

typedef struct {
    u128 q[3];
} Block48;

typedef struct {
    u8 pad0[0x24];
    f32 scale;
} Class;

extern f32 rand_range_pal(f32, f32);
extern u8 *moby_spawn_pal(s32, s32);
extern void tracked_moby_remove(s32);
extern s32 tracked_moby_add(u8 *);
extern void moby_set_rgb_packed(u8 *, u32);
extern void func_00474368(u8 *, s32, s32);
extern void copy_aligned(void *destination, const void *source, u32 bytes);
extern void moby_set_up_axis(u8 *, u128, s32);
extern void moby_add_joint_modifier(u8 *, s32, u8 *);
extern void moby_update_bounds(u8 *);
extern Range vehicle_wreck_pulse_rate_range;
extern Range D_00221610;

static inline void copy48(Block48 *d, Block48 *s) {
    *d = *s;
}

typedef struct {
    u8 pad0[0x40];
    u8 flags[4];
} MVars;

/* Spawns a moby of class 0x20AB as a copy of the source moby's look, scale and position, gives
   it the velocity, sets up its four wheel parts with random spins and returns it, or 0. Probably
   the wreck of a vehicle. */
u8 *vehicle_wreck_spawn(u8 *source, u8 *owner, u128 velocity, s32 kind, f32 damage) {
    u8 *wreck;
    u8 *source_vars;
    u8 *wreck_vars;
    f32 *p;
    s32 i;
    s32 j;

    wreck = moby_spawn_pal(0x20AB, 0x210);
    if (wreck == 0) {
        return 0;
    }
    if (source == 0) {
        return 0;
    }
    source_vars = *(u8 **)(source + 0xAC);
    wreck[0x30] = source[0x30];
    wreck_vars = *(u8 **)(wreck + 0xAC);
    *(u16 *)(wreck + 0x32) = *(u16 *)(source + 0x32);
    wreck[0x23] = source[0x23];
    *(s32 *)(wreck + 0x60) = *(s32 *)(source + 0x60);
    wreck[0x31] = 1;
    *(u16 *)(wreck + 0x34) |= 4;
    *(s32 *)(wreck + 0xB8) = *(s32 *)(owner + 0x2EF0);
    tracked_moby_remove(*(s32 *)(source_vars + 0x64));
    *(s32 *)(wreck_vars + 0x94) = tracked_moby_add(wreck);
    moby_set_rgb_packed(wreck, *(s32 *)(wreck + 0x60));
    func_00474368(wreck, 4, -1);
    *(f32 *)(wreck + 0x70) = (*(Class **)(wreck + 0x24))->scale * (*(f32 *)(source + 0x70) / (*(Class **)(source + 0x24))->scale);
    *(u128 *)(wreck + 0x10) = *(u128 *)(source + 0x10);
    *(u128 *)(wreck_vars + 0xB0) = velocity;
    *(u16 *)(wreck_vars + 0x48) = *(u16 *)(source_vars + 0x44);
    *(f32 *)(wreck_vars + 0x90) = damage;
    *(s32 *)(wreck_vars + 0x98) = kind;
    *(u16 *)(wreck_vars + 0x4A) = 0;
    copy_aligned(wreck_vars, source_vars, 0x40);
    copy48((Block48 *)(wreck + 0xC0), (Block48 *)(source + 0xC0));
    moby_set_up_axis(wreck, *(u128 *)(wreck_vars + 0xB0), 1);
    p = (f32 *)(wreck_vars + 0x60);
    for (i = 0; i < 4; i++) {
        p[4] = (f32)i * 0.25f;
        p[8] = rand_range_pal(vehicle_wreck_pulse_rate_range.lo, vehicle_wreck_pulse_rate_range.hi) * 0.0200000014f;
        p[0] = rand_range_pal(D_00221610.lo, D_00221610.hi);
        p++;
    }
    for (j = 0; j < 4; j++) {
        ((MVars *)wreck_vars)->flags[j] = 1;
        if (wreck_vars[0x111 + j * 0x40] == 0) {
            moby_add_joint_modifier(wreck, j, wreck_vars + 0x110 + j * 0x40);
        }
    }
    moby_update_bounds(wreck);
    *(f32 *)(wreck + 0xC) = *(f32 *)(source + 0xC);
    return wreck;
}
