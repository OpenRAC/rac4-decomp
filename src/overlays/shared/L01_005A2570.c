/* cflags: @divpad -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0xBC - 0x32];
    s16 fBC;
} Moby;

typedef struct {
    u8 pad0[0x18];
    Moby *f18;
    u8 pad1C[0x48 - 0x1C];
    s32 f48;
    s32 f4C;
    u8 pad50[0x74 - 0x50];
    s32 f74;
} Body;

typedef struct {
    vu0_q f0;
    Moby *f10;
    s16 f14;
    s16 f16;
    s16 f18;
    u8 pad1A[2];
    u16 f1C;
    u16 f1E;
    f32 f20;
    s32 f24;
    u8 pad28[0x3D - 0x28];
    u8 f3D;
    u8 f3E;
    s8 f3F;
    u8 pad40[8];
    f32 f48;
    u8 pad4C[4];
    Moby *f50[8];
    f32 f70[8];
} Contact;

typedef struct {
    u8 pad0[0xE0];
    vu0_q fE0;
    u8 padF0[0x2EF0 - 0xF0];
    Moby *f2EF0;
} Player;

extern s32 D_0021E824;
extern Player *hero_pointers[];
extern void *libc_memset(void *, s32, u32);
extern f32 rand_range(f32, f32);
extern Body *func_00476690(Moby *);
extern Contact *func_0047BBD8(Moby *);
extern s16 func_0047BC10(void *);
extern void func_L00_005F1430(Moby *);
extern s32 func_L01_00569CB0(Moby *, Moby *);
extern void func_L01_005A2230(Moby *, Contact *, s32);
extern s32 shot_path_is_clear(Moby *, vu0_q, f32, f32);
extern vu0_q moby_random_volume_point(void *, s32);

/* v with 1 in its w lane. */
static __inline__ vu0_q set_w1(vu0_q v) {
    __asm__("vmove.w %0, $vf0" : "+j"(v));
    return v;
}

/* Distance between two points. */
static __inline__ f32 distance(vu0_q a, vu0_q b) {
    vu0_q saved[2];

    b = vu0_sub_xyz(a, b);
    return vu0_read_x(vu0_sqrt(vu0_sum_lo_xyz(vu0_mul(b, b), vu0_ones()), saved));
}

/* Square of the distance between two points seen from above. */
static __inline__ f32 distance2_xy(vu0_q a, vu0_q b) {
    vu0_q saved[1];

    b = vu0_sub_xyz(a, b);
    saved[0] = vu0_sum_xy(vu0_square(b));
    return vu0_read_x(saved[0]);
}

/* Picks a target by chance, each weighted by the difference of two counts of its body. */
static __inline__ void pick_by_chance(Moby *moby, Contact *contact) {
    f32 chance[8];
    f32 total = 0.0f;
    s32 i;

    libc_memset(chance, 0, 32);
    for (i = 0; i < 8; i++) {
        if (contact->f50[i] != 0 && (!(contact->f70[i] <= contact->f48) || !(contact->f1C & 0x100))) {
            Body *body = func_00476690(contact->f50[i]);

            if (body != 0) {
                chance[i] = body->f48 - body->f4C;
                total += chance[i];
            }
        }
    }
    if (total <= 0.0f) {
        func_L00_005F1430(moby);
    } else {
        s32 picked = 0;
        f32 roll = rand_range(0.0f, total);
        s32 i;

        for (i = 0; i < 8 && !picked; i++) {
            if (roll < chance[i]) {
                func_L01_005A2230(moby, contact, i);
                picked = 1;
            } else {
                roll -= chance[i];
            }
        }
        if (!picked) {
            func_L00_005F1430(moby);
        }
    }
}

/* Picks a target out of the eight that a contact has listed, by chance or by the best score, and returns it. */
Moby *func_L01_005A2570(Moby *moby) {
    Contact *contact = func_0047BBD8(moby);

    if (contact == 0) {
        return 0;
    }
    contact->f24 = -1;
    if (contact->f16 != 2) {
        s32 chosen = -1;
        s32 chosen_near = 0;
        f32 best = 0.0f;
        s32 chosen_foe = 0;
        s32 i;

        if (contact->f1C & 0x200) {
            pick_by_chance(moby, contact);
        } else {
            for (i = 0; i < 8; i++) {
                if (contact->f50[i] != 0) {
                    s32 near = contact->f48 < contact->f70[i];
                    Body *body;
                    f32 score;
                    s32 foe;
                    Contact *other;

                    if (!near && ((contact->f1C & 0x100) || chosen_near)) {
                        continue;
                    }
                    body = func_00476690(contact->f50[i]);
                    if (body == 0) {
                        continue;
                    }
                    score = body->f48 - body->f4C;
                    score /= distance(moby->f10, contact->f50[i]->f10);
                    body = func_00476690(moby);
                    if (body != 0 && body->f18 == contact->f50[i]) {
                        score *= 2.0f;
                    }
                    if (contact->f50[i]->f31 == 0) {
                        score *= 0.66f;
                    }
                    if (contact->f50[i]->fBC == 0x23F7 && moby->f31 == 0) {
                        score *= 0.33f;
                    }
                    other = func_0047BBD8(contact->f50[i]);
                    if (other != 0 && (other->f1C & 0x1000)) {
                        score *= 0.1f;
                    }
                    if (func_0047BC10(contact->f50[i]) == 0x10) {
                        score *= 2.0f;
                    }
                    foe = 0;
                    if (func_0047BC10(contact->f50[i]) == 1 && func_0047BC10(moby) == 8) {
                        if (func_L01_00569CB0(moby, contact->f50[i])) {
                            foe = 1;
                        }
                    }
                    if ((near && !chosen_near) || (foe == chosen_foe && best < score) || (chosen_foe && !foe && (!chosen_near || near))) {
                        chosen_foe = foe;
                        best = score;
                        chosen = i;
                        chosen_near = near;
                    }
                }
            }
            if (chosen >= 0) {
                func_L01_005A2230(moby, contact, chosen);
            } else {
                func_L00_005F1430(moby);
            }
        }
    }
    if (contact->f10 != 0) {
        s32 i;
        s32 kind;

        contact->f24 = contact->f3D;
        kind = func_0047BC10(contact->f10);
        if (kind == 1 && D_0021E824 != 1) {
            Player *player;
            for (i = 0, player = hero_pointers[0]; i < 10; i++, player = hero_pointers[i]) {
                if (player != 0 && contact->f10 == player->f2EF0) {
                    contact->f0 = player->fE0;
                }
            }
        } else if (kind == 1 || (contact->f1C & 0x80) || (contact->f1C & 0x1000)) {
            contact->f0 = vu0_scale_xyz(contact->f10->f0, vu0_const_x(0x3A800000));
            contact->f0 = set_w1(contact->f0);
        } else {
            contact->f0 = moby_random_volume_point(contact->f10, func_00476690(contact->f10)->f74);
        }
        if (contact->f1C & 0x800) {
            contact->f3F = shot_path_is_clear(moby, contact->f0, contact->f20, 0.3f);
        }
        return contact->f10;
    } else {
        f32 nearest = 1000000.0f;
        s32 i;

        for (i = 0; i < 8; i++) {
            if (contact->f50[i] != 0) {
                f32 d = distance2_xy(moby->f10, contact->f50[i]->f10);

                if (d < nearest) {
                    contact->f24 = i;
                    nearest = d;
                }
            }
        }
    }
    return contact->f10;
}
