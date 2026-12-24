/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 pad20[0x31 - 0x20];
    u8 f31;
    u8 pad32[0xAC - 0x32];
    struct MobyData *data;
    u8 padB0[0xBC - 0xB0];
    s16 fBC;
} Moby;

typedef struct MobyData {
    u8 pad0[0x47C];
    s32 f47C;
    u8 pad480[0x4A4 - 0x480];
    s32 f4A4;
} MobyData;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x25CC - 0xB0];
    s32 f25CC;
    u8 pad25D0[0x2E20 - 0x25D0];
    f32 f2E20;
} Player;

typedef struct {
    vu0_q pos;
    u8 pad10[0x390 - 0x10];
    vu0_q facing;
    u8 pad3A0[0x470 - 0x3A0];
} Slot;

typedef struct {
    u8 pad0[0x6B0];
    Moby *list[6];
    u8 pad6C8[0x734 - 0x6C8];
    s32 count[2];
} Data;

typedef struct {
    u8 pad0[0xB8];
    struct {
        u8 pad0[0xAC];
        Data *data;
    } *link;
} Object;

extern Slot D_00230280[];
extern Player *func_00510BE8(s32);
extern s32 func_0053F550(void *);
extern Player *func_L00_00508518(void);
extern s32 func_L01_0050E650(u8 *, s32);

static __inline__ vu0_q read_row(const vu0_q *row) {
    return *row;
}

/* Give each of the two players one more turret of the object's list: the best
 * scored by distance and facing, up to two per player. */
void func_L01_0050EA18(Object *object) {
    Data *d = object->link->data;
    Player *players[2];
    vu0_q saved[2];
    s32 i;
    s32 k;

    if (object->link == 0) {
        return;
    }
    players[0] = func_00510BE8(0);
    players[1] = func_00510BE8(1);
    for (i = 0; i < 2; i++) {
        if (d->count[i] < 2) {
            Player *p = players[i];
            s32 t;

            if (!(p->f2E20 <= 0.0f || (t = p->f25CC) == 0x39 || t == 0x68 || t == 0x6A || t == 0x76 || t == 0x7A ||
                  t == 0x7B || t == 0x7E || t == 0x7F || t == 0x94 || t == 0x99 || func_0053F550(p))) {
                f32 best = 1000.0f;
                s32 found = -1;

                for (k = 0; k < 6; k++) {
                    Moby *m = d->list[k];
                    MobyData *md;
                    Player *p2;
                    vu0_q diff;
                    f32 len;
                    vu0_q dir;
                    vu0_q facing;
                    vu0_q dot;
                    vu0_q *unit;
                    vu0_q place;
                    vu0_q ones;
                    s32 acc;
                    f32 a;
                    f32 score;

                    if (m != 0 && m->fBC == 0x2689 && m->pad20[0] != 0xFE && m->pad20[0] != 0xFD && m->pad20[0] != 0 &&
                        m->pad20[0] < 4 && m->f31 != 0) {
                        md = m->data;
                        if (md->f47C == -1 && md->f4A4 <= 0) {
                            p2 = players[i];
                            if (p2 == 0) {
                                p2 = func_L00_00508518();
                            }
                            diff = vu0_sub_xyz(m->pos, p2->pos);
                            len = vu0_read_x(vu0_sqrt(vu0_sum_xy(vu0_mul(diff, diff)), saved));
                            if (!(len < 10.0f)) {
                                unit = &dir;
                                place = m->pos;
                                ones = vu0_ones();
                                dir = vu0_sub_xyz(place, D_00230280[i].pos);
                                facing = read_row(&D_00230280[i].facing);
                                vu0_normalize_in(unit, saved);
                                dot = vu0_sum_acc(vu0_mul(facing, dir), ones, acc);
                                saved[0] = dot;
                                a = -vu0_read_x(dot) + 2.0f;
                                a = a * a * a * 20.0f;
                                score = len + a;
                                if (!func_L01_0050E650((u8 *)object, i)) {
                                    score += 50.0f;
                                }
                                if (score < best) {
                                    best = score;
                                    found = k;
                                }
                            }
                        }
                    }
                }
                if (found != -1) {
                    d->list[found]->data->f47C = i;
                    d->count[i]++;
                    return;
                }
            }
        }
    }
}
