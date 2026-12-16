/* cflags: -mvu0-use-vf0-vf4 -mno-split-addresses */
/* PAL SCES_532.85 near miss. BYTES 43/896 (15 words differ).
 * First differing words at +0x124, +0x13C, +0x140, +0x144.
 * Review the remaining code generation differences.
 * Reproduce with python3 tools/check_func.py --version pal func_L01_003EC1F0 nonmatching/pal/shared/func_L01_003EC1F0.c --diff
 */
#include "common.h"
#include "vu0.h"
typedef vu0_q Q;
typedef struct Object Object;
typedef struct Player Player;
struct Player {
    u8 pad[20];
    void (**ops)(Player *, int, int, int, int);
    u8 a[0x38c - 24];
    int time;
    u8 b[0x3ba - 0x390];
    s16 mode;
    u8 c[0x22f8 - 0x3bc];
    u8 flag;
    u8 d[0x2310 - 0x22f9];
    int frames;
    u8 e[0x25cc - 0x2314];
    int kind;
    u8 f[0x265a - 0x25d0];
    u8 hold;
    u8 g[18];
    u8 active;
    u8 h[0x2f00 - 0x266e];
    int index;
};
typedef struct {
    Q pos[4];
    s16 timer, count;
    int id;
    Player *player;
    u8 gap[10];
    s16 ready;
    int pad, ticks, other;
    Object *peer;
} Data;
struct Object {
    Q pad, pos;
    u8 state, a[15], alpha, b[23];
    int value;
    u8 c[8], anim, flags, d[17], active, e[68];
    Data *data;
    Q extra, axis[3];
};
extern u8 D_002206F0, D_002206FB[];
extern int D_0021E8A4;
extern Q *D_00220E70;
extern void func_00511F00(Object *, Player **);
extern void func_00474368(Object *, int, int);
extern int func_00523B98(Player *, int, int, int);
extern int func_L00_006CF328(Player *, int);
extern void func_00474260(Object *, int, int, int, f32);
extern void func_L01_003EB5A8(Object *, Player *);
extern int func_00523BD8(Player *, int, int, void *);
extern void func_L01_003EB020(Object *, Player *, void *);
extern void func_004E2EF0(int, int, Object *);
extern void func_00523B20(Player *, int, int, int, int, int);
extern void func_005179B0(Player *);
extern void func_00439550(int, int);
extern int func_L01_00535D10(int, int);
void func_L01_003EC1F0(Object *o) {
    Q buf[5];
    Data *d = o->data;
    Player *p;
    int result;
    if (!o->state) {
        o->alpha = 255;
        d->count = 0;
        d->id = -1;
        func_00511F00(o, &d->player);
        d->ready = 1;
        func_00474368(o, 1, -1);
    }
    p = d->player;
    if (p->kind == 1)
        p->ops[15](p, 29, 1, 0, 1);
    if (D_002206F0 && p && !p->active && !func_00523B98(p, 0, 1, 0) && !func_L00_006CF328(p, 0)) {
        D_002206FB[0] = 1;
        return;
    }
    if (o->flags & 2) {
        if (o->anim != 1)
            func_00474260(o, 1, 2, 0, 0.f);
        else if (D_0021E8A4 == 1)
            o->value = 0;
    }
    d->pos[0] = vu0_add_xyz(vu0_rotate_resident(*D_00220E70, o->axis[0], o->axis[1], o->axis[2]), o->pos);
    func_L01_003EB5A8(o, p);
    if (o->active == 1)
        result = func_00523BD8(p, 0, 1, buf);
    if (o->active &&
        (((func_L00_006CF328(p, 0) || p->mode) && p->frames >= 19) || result == 8 || result == 4)) {
        d->timer = 17;
        d->count++;
        d->ticks = 0;
        if (result == 8) {
            func_L01_003EB020(o, p, buf);
            o->active = 0;
            d->peer->active = 1;
        } else if (result == 4 && d->ready == 1) {
            func_004E2EF0(4, 0, o);
            d->ready = 0;
        }
    } else {
        if (p->mode && p->flag == 1) {
            p->flag = 0;
            func_00523B20(p, 2, -1, -1, 0, 0);
        }
        if (!func_L00_006CF328(p, 0) || !p->time)
            d->ticks++;
        if (p->time >= 13 && d->ticks >= 8)
            func_005179B0(p);
        if (d->ticks >= 18)
            d->ready = 1;
        if (d->timer <= 0)
            d->count = 0;
    }
    if ((result != 8 || !p->hold) && d->id >= 0) {
        func_00439550(d->id, p->index);
        d->id = -1;
    }
    if (d->id > 0 && !func_L01_00535D10(d->id - 1, p->index))
        d->id = -1;
}
