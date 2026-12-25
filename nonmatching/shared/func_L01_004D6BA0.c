/* Not matching yet: SIZE ours 552 / disc 564 (tools/try_func.py func_L01_004D6BA0 --diff). Not part of the build. */
/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad000[0x1A0];
    s32 f1A0;
    s32 f1A4;
} Pad;

typedef struct {
    u8 pad0000[0x2F00];
    Pad *f2F00;
} Player;

typedef struct {
    u8 pad000[0x2B8];
    Player *f2B8;
} Seat;

typedef struct {
    u8 pad000[0x248];
    s32 f248;
    s32 f24C;
    u8 pad250[0x268 - 0x250];
    Seat *f268;
    u8 pad26C[4];
    vu0_q f270;
    u8 pad280[0x380 - 0x280];
    vu0_q f380;
} Vars;

typedef struct {
    u8 pad00[0x54];
    u8 f54;
    u8 f55;
    u8 pad56[0xAC - 0x56];
    Vars *vars;
} Moby;

extern void func_00473868(void *, s32, s32, f32);
extern void func_004737F0(void *, s32, f32);
extern s32 func_004534D0(s32 *);
extern void func_0046C880(void *, s32, vu0_q *);
extern void func_00438C90(s32, void *);
extern s32 func_L01_006B5358(void *, s32, u8, s32, vu0_q *, s32);

/* The dot product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    vu0_q sum = vu0_sum_slot_xyz(vu0_mul(a, b), vu0_ones(), saved);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* Turns the two barrels of a gun to the stick, and fires the next one: from its joint to the target, or straight ahead when
 * the target is behind it. */
void func_L01_004D6BA0(Moby *moby) {
    Vars *vars = moby->vars;
    Player *player = vars->f268->f2B8;

    if ((player->f2F00->f1A4 & 0xA8) && vars->f24C == 0) {
        func_00473868(moby, vars->f248, 6, 2.0f);
    } else if (player->f2F00->f1A0 & 0xA8) {
        if (vars->f24C == 6 && moby->f54 != (vars->f248 ^ 1)) {
            func_00473868(moby, vars->f248 ^ 1, 4, 4.0f);
        }
    } else if (moby->f55 & 2) {
        func_004737F0(moby, 2, 0.0f);
    }
    if (func_004534D0(&vars->f24C) && (player->f2F00->f1A0 & 0xA8)) {
        vu0_q m[4];
        vu0_q aim;
        f32 speed = 1.2500001f;

        func_0046C880(moby, vars->f248 + 2, m);
        aim = vu0_sub_xyz(vars->f380, m[3]);
        if (dot(aim, m[0]) > 0.0f) {
            aim = vu0_resize_at(&aim, speed);
        } else {
            aim = vu0_resize_at(&vars->f270, speed);
        }
        func_00438C90(0x1B, player->f2F00);
        func_L01_006B5358(player, 0xB, vars->f248, 0, &aim, 1);
        vars->f24C = 8;
        vars->f248 ^= 1;
    }
}
