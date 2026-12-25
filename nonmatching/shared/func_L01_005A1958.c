/* Not matching yet: SIZE ours 484 / disc 480 (tools/try_func.py func_L01_005A1958 --diff). Not part of the build. */
/* cflags: -O2 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    s32 f10;
} Shape;

typedef struct {
    u8 pad0[0x24];
    Shape *shape;
    u8 pad28[0x98 - 0x28];
    s32 f98;
    u8 pad9C[0xBC - 0x9C];
    s16 type;
} Moby;

typedef struct {
    u8 pad0[0x2B0];
    void *f2B0;
} Holder;

typedef struct {
    u8 pad0[0x2EF0];
    Moby *moby;
    Holder *holder;
} Player;

typedef struct {
    u8 pad0[0x2C];
    s16 f2C;
    u8 pad2E[0x3E - 0x2E];
    u8 f3E;
    u8 pad3F[0x70 - 0x3F];
    f32 f70[1];
} Vars;

typedef struct {
    u8 pad0[0x74];
    s32 f74;
} Link;

extern Player *D_003660F8[];
extern void *D_00242358[];
extern Link *func_00476690(void *);
extern vu0_q func_L01_005A6D08(Moby *, s32);
extern s32 func_00441088(vu0_q *, vu0_q *, s32, s32, s32);

/* A share within 0 and 100. */
static __inline__ f32 within(f32 value) {
    return fmax_asm(fmin_asm(value, 100.0f), 0.0f);
}

static __inline__ void add(f32 *value, f32 count, f32 rate) {
    *value += count * rate;
}

static __inline__ f32 share(f32 part, f32 whole) {
    return part / whole;
}


static __inline__ void keep_within(f32 *value) {
    *value = within(*value);
}

static __inline__ void keep_at(f32 *values, s32 index) { values[index] = fmax_asm(fmin_asm(values[index], 100.0f), 0.0f); }
static __inline__ f32 within2(f32 value, f32 low, f32 high) { return fmax_asm(fmin_asm(value, high), low); }
static __inline__ f32 within3(f32 value) { f32 high = 100.0f; f32 low = 0.0f; return fmax_asm(fmin_asm(value, high), low); }
static __inline__ f32 within4(f32 value) { value = fmin_asm(100.0f, value); return fmax_asm(value, 0.0f); }

static __inline__ f32 times(f32 a, s32 b) { return a * b; }
static __inline__ f32 times2(s32 b, f32 a) { return a * b; }
/* Brings the share of one watcher up to date: it grows while the way to the moby is free or the moby is the
 * player's own, falls otherwise, and stays within 0 and 100. */
void func_L01_005A1958(Vars *vars, Moby *moby, s32 index, vu0_q from, s32 count) {
    vu0_q start = from;
    vu0_q end;
    s32 hidden;
    s32 seen = 0;
    s32 own;
    f32 value;
    f32 rate;
    f32 amount;

    end = func_L01_005A6D08(moby, func_00476690(moby)->f74);
    hidden = moby->f98 != 0;
    moby->f98 = 0;
    if (vars->f2C != 0 || !func_00441088(&start, &end, 2, 0, 0)) {
        seen = 1;
    }
    own = seen;
    if (hidden) {
        moby->f98 = moby->shape->f10;
    }
    amount = count;
    if (!own && moby->type == 0x23F7) {
        Player *found = NULL;
        s32 i;

        Player *player;
        for (i = 0, player = D_003660F8[0]; i < 10; i++, player = D_003660F8[i]) {
            if (player != NULL && player->moby == moby) {
                found = player;
                break;
            }
        }
        if (found->holder != NULL && found->holder->f2B0 == D_00242358[0]) {
            own = 1;
        }
    }
    vars->f70[index] *= (f32)(vars->f3E - 1) / (f32)vars->f3E;
    vars->f70[index] += own ? count * (100.0f / vars->f3E) : count * 0.0f;
    vars->f70[index] = within(vars->f70[index]);
}
