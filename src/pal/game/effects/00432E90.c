/* cflags: -mvu0-use-vf0-vf5 @divpad */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q pos;
    u8 pad20[0x4A];
    s16 f6A;
} Moby;

typedef struct {
    u8 pad00[0x38];
    f32 f38;
    s16 f3C, f3E;
    s16 f40, f42;
    s16 f44, f46;
    u8 pad48[2];
    s16 f4A;
    f32 f4C;
    f32 f50;
    f32 f54;
    u8 pad58[8];
    s32 f60;
    s32 f64;
    u8 pad68[4];
    s16 f6C;
    u8 pad6E[2];
    s16 f70;
} Blast;

typedef struct {
    u8 pad00[2];
    u8 f2;
    u8 f3;
    u8 pad04[5];
    u8 f9;
} Part;

extern u8 *D_00270A18[];
extern Moby *func_0046C1F0(s32, s32);
extern void func_00432C80(Moby *, Blast *, s32);
extern s32 func_00472E70(s32, s32);
extern f32 func_00472EB8(f32, f32);
extern void func_0047A110(vu0_q *, vu0_q, f32, f32, f32);
extern Part *func_00495C00(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32);
extern s32 func_00472E40(s32);
extern f32 func_00472F10(f32, f32);
extern Part *func_00495140(vu0_q *, vu0_q *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_00432B98(Moby *, Blast *);
extern void func_00474368(Moby *, s32, s32);

/* Creates an explosion from its description: a moby, sprites that spin outwards in two random sets, damage if the
 * description has any, and a fuse if it has one. Returns the moby, or none. */
Moby *func_00432E90(Blast *blast, s32 pieces) {
    Moby *moby;
    vu0_q pos, dir;
    f32 speed;
    s32 i, j, count;
    Part *part;

    if (pieces <= 0) {
        return 0;
    }
    moby = func_0046C1F0(0x1F8C, pieces * 0x30 + 0x40);
    if (blast == 0 || moby == 0) {
        return 0;
    }
    func_00432C80(moby, blast, pieces);
    count = func_00472E70(blast->f3E, blast->f3C);
    speed = blast->f38 * func_00472EB8(0.0f, 0.015f);
    for (i = 0; i < count; i++) {
        s32 life = (func_00472E70(blast->f42, blast->f40) * 5 + 2) / 6;
        f32 size = blast->f38 * func_00472EB8(0.9f, 1.5f);
        f32 distance = blast->f38 * blast->f50;
        f32 yaw, end;
        vu0_q start = moby->pos;

        pos = start;
        end = size + size;
        yaw = func_00472EB8(-3.1415927f, 3.1415927f);
        func_0047A110(&pos, start, distance, yaw, func_00472EB8(-3.1415927f, 3.1415927f));
        dir = vu0_sub_xyz(pos, moby->pos);
        dir = vu0_resize_at(&dir, speed);
        part = func_00495C00(&pos, &dir, life, func_00472E70(-1, 1), blast->f60, 0, 0,
                             size * 210000.0f, end * 210000.0f, 0.0f);
        if (part != 0) {
            part->f9 = 0xF2;
            part->f2 = D_00270A18[0x61][3];
            if (blast->f6C > 0 && func_00472E40(blast->f6C) == 0) {
                part->f3 = 0x44;
            }
        }
    }
    count = func_00472E70(blast->f46, blast->f44);
    for (j = 0; j < count; j++) {
        f32 distance, yaw;
        s32 fade, life;
        vu0_q start = moby->pos;

        pos = start;
        distance = blast->f38 * blast->f50;
        yaw = func_00472EB8(-3.1415927f, 3.1415927f);
        func_0047A110(&pos, start, distance, yaw, func_00472EB8(-3.1415927f, 3.1415927f));
        dir = vu0_sub_xyz(pos, moby->pos);
        dir = vu0_resize_at(&dir, blast->f38 * func_00472EB8(0.15f, 0.3f));
        fade = func_00472F10(2.0f, 5.0f);
        life = (func_00472E70(blast->f4A, blast->f4A) * 5 + 2) / 6;
        part = func_00495140(&pos, &dir, life, blast->f64, fade, 0x7F, 0x7F,
                             blast->f38 * (func_00472EB8(blast->f4C * 0.5f, blast->f4C) * 210000.0f), 0.0f, 0.0f, 1);
        if (part != 0) {
            part->f9 = 0xF2;
        }
    }
    if (blast->f54 > 0.0f) {
        func_00432B98(moby, blast);
    }
    if (blast->f70 <= 0) {
        func_00474368(moby, 2, -1);
    } else {
        func_00474368(moby, 1, -1);
        moby->f6A = blast->f70;
    }
    return moby;
}
