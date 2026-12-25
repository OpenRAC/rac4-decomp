/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf7 @divpad */
#include "common.h"

#include "vu0.h"

typedef struct {
    vu0_q velocity;
    vu0_q position;
    vu0_q last;
    f32 f30;
    s32 age;
    f32 trail;
} ProjectileState;

typedef struct {
    u8 pad[0x18];
    u8 *entry;
    vu0_q point;
} CollContext;

typedef struct {
    u8 pad0[0x1A];
    u16 type;
    u8 pad1C[0x14];
} Query;

extern s32 func_004416B0(vu0_q *, vu0_q *, s32, u8 *, Query *);
extern void func_00474B88(Query *, u8 *, s32, vu0_q, f32);
extern void func_004EF038(s32);
extern void func_004EF188(void);
extern void func_00474368(u8 *, s32, s32);
extern void func_L01_00446CA8(vu0_q *, s32);
extern void func_0046C6B0(u8 *);
extern f32 func_00472EB8(f32, f32);
extern u8 *func_00493BD0(vu0_q *, s32, s32, f32, f32);
extern void func_00449A28(s32 *, void (*)(u8 *), u8 *);
extern void func_L01_004467F0(u8 *);

extern CollContext D_00239840;
extern s32 D_00222B9C;

static __inline__ s32 check(CollContext *context)
{
    u8 *entry = context->entry;
    s32 valid = 0;

    if (entry != 0 && entry[0x20] != 0xFE && entry[0x20] != 0xFD &&
        (*(s16 *)(entry + 0xBC) == 0x186D || *(s16 *)(entry + 0xBC) == 0x10A9)) {
        valid = 1;
    }
    return (u8)valid;
}

static __inline__ s32 trace(vu0_q *from, vu0_q *to, u8 *moby, Query *query)
{
    s32 hit;

    func_004EF038(-1);
    hit = func_004416B0(from, to, 0, moby, query);
    if (hit) {
        if (check(&D_00239840)) {
            u8 *other = D_00239840.entry;
            if ((u8)(other[0x20] ^ 3) == 0) {
                func_00474368(other, 4, -1);
            }
        }
    }
    func_004EF188();
    return hit;
}

/* Moves a projectile along its velocity, ends it on a hit or after 60 frames and leaves a trail. */
void func_L01_00446408(u8 *moby)
{
    ProjectileState *state = *(ProjectileState **)(moby + 0xAC);
    Query query;
    vu0_q from;
    s32 hit;
    u8 *spark;
    vu0_q step;
    vu0_q *source;

    state->age++;
    step = vu0_resize_copy(state->velocity, 0.8000001f);
    state->position = vu0_add_xyz(state->position, step);
    if ((f32)state->age >= 5.0f) {
        step = vu0_resize_copy(state->velocity, 2.0000002f);
        state->last = vu0_add_xyz(state->last, step);
        step = vu0_resize_copy(state->velocity, 2.0000002f);
        state->position = vu0_add_xyz(state->position, step);
    }
    if ((f32)state->age >= 60.0f) {
        func_L01_00446CA8(&state->position, 0x14);
        func_0046C6B0(moby);
        return;
    }
    source = &state->last;
    if (state->age >= 3) {
        source = &state->position;
    }
    from = *source;
    step = vu0_resize_at(&state->velocity, 0.080000006f);
    func_00474B88(&query, moby, 0x801, step, state->f30);
    query.type = *(u16 *)(moby + 0xBC);
    hit = trace(&from, &state->position, moby, &query);
    if (hit && D_00239840.entry != *(u8 **)(moby + 0xB8)) {
        state->position = D_00239840.point;
        func_L01_00446CA8(&D_00239840.point, 0x14);
        func_0046C6B0(moby);
        return;
    }
    state->trail += 0.6f;
    if (state->trail > 1.0f) {
        spark = func_00493BD0(&state->position, 0, 0x1560FF60, func_00472EB8(0.1f, 0.5f), 1050.0f);
        if (spark != 0) {
            spark[1] = 0;
        }
        state->trail -= 1.0f;
    }
    func_00449A28(&D_00222B9C, func_L01_004467F0, moby);
}
