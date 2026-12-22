/* cflags: -G8 */
#include "common.h"

typedef struct {
    u8 pad0[9];
    s8 f9;
    s8 fA;
    u8 padB[3];
    s8 fE;
    u8 padF[0x26 - 0xF];
    u8 f26;
    u8 f27;
    u8 f28;
    u8 pad29[0x32 - 0x29];
    u8 f32_;
} Sys;
typedef struct {
    s32 f0;
    s32 f4;
    u8 x[10];
    u8 y[10];
    u8 z[10];
    u8 a[10];
    u8 b[10];
    u8 c[10];
    s32 next[2];
    s32 last[2];
    u8 pad54[0x6C - 0x54];
    s32 held[2];
} Data;
typedef struct {
    u8 pad0[0xAC];
    Data *data;
} Object;
typedef struct {
    u8 pad0[0x594];
    u8 f594[10];
    u8 f59E[10];
    u8 pad5A8[0x5B4 - 0x5A8];
    f32 time[2];
} Board;
typedef struct {
    u8 pad0[0x218];
    s32 now;
} Game;
typedef struct {
    u8 pad0[0x2F10];
    s32 slot;
    s32 side;
} Player;
typedef struct {
    s32 kind;
    s32 count;
    s32 good;
    s32 n[5];
} Cand;

extern Sys *D_0021DFF0;
extern s32 D_0021DDB8;
extern Board D_L41_0036D600;
extern Player *D_L41_00344C38[10];
extern Game D_00172160;

extern s32 func_L41_0040F218(s32);
extern s32 func_L41_0040F578(Object *, s32);
extern void func_L41_0040F5C0(Object *, s32, s32, s32);
extern s32 func_L41_0040F6B8(Object *, s32);
extern void func_L41_0040F700(Object *, s32, s32);
extern s32 func_L41_0040F778(Object *, s32);
extern void func_L41_0040F7C0(Object *, s32, s32, s32, s32);
extern f32 func_L41_0040F390(Object *, s32);
extern s32 func_L41_0040DED8(s32);
extern s32 func_00472560(s32);

static inline u8 *at(u8 *p, s32 i)
{
    return p + i;
}

s32 func_L41_0040F880(Object *obj, s32 mode)
{
    Data *d = obj->data;
    s32 i;

    if (mode != 0) return 0;
    if (D_0021DFF0->f32_ != 0) return 0;
    if (D_0021DFF0->fA != 0) return 0;
    if (D_0021DFF0->f9 == 0) return 0;
    if (D_0021DFF0->fE != 0) {
        if (D_0021DFF0->f27 == 3) {
            for (i = 0; i < 2; i++) {
                f32 need = 60.0f;
                s32 *h = &d->held[i];

                if (need <= D_L41_0036D600.time[i] && *h == 0) {
                    u8 *q = &D_L41_0036D600.f59E[i];
                    u8 u = q[-10];
                    u8 w = q[0];
                    s32 kind = 1;
                    s32 item;

                    if (u) kind = 2;
                    if (w) kind = 3;
                    item = func_L41_0040F218(kind);
                    if (D_0021DFF0->f28 == 0) {
                        if (!func_L41_0040F578(obj, i) && item) {
                            func_L41_0040F5C0(obj, i, kind, item);
                        }
                    } else {
                        if (!func_L41_0040F778(obj, i) && item) {
                            func_L41_0040F7C0(obj, i, kind, item, D_00172160.now);
                        }
                    }
                }
            }
        } else if ((D_0021DDB8 & 3) == (((s32)obj >> 8) & 3)) {
            Cand cand[2];
            s32 m;

            s32 list[5];
            s32 j;
            s32 k;
            Player *pl;

            for (m = 0; m < 2; m++) {
                u8 u = D_L41_0036D600.f594[m];
                u8 w = D_L41_0036D600.f59E[m];
                s32 kind = 1;

                if (u) kind = 2;
                if (w) kind = 3;
                cand[m].kind = kind;
                cand[m].count = 0;
                cand[m].good = 0;
                {
                    s32 q;

                    for (q = 0; q < 5; q++) {
                        cand[m].n[q] = 0;
                    }
                }
                if (D_L41_0036D600.time[m] >= 60.0f && d->held[m] == 0) {
                    if (d->next[m] == 0 && !func_L41_0040F6B8(obj, m)) {
                        s32 t = func_L41_0040DED8(m);

                        d->next[m] = D_00172160.now + t;
                        d->last[m] = D_00172160.now + t;
                        func_L41_0040F700(obj, m, d->next[m]);
                    }
                } else {
                    if (d->next[m] != 0 && !func_L41_0040F6B8(obj, m)) {
                        d->next[m] = 0;
                        d->last[m] = 0;
                        func_L41_0040F700(obj, m, d->next[m]);
                    }
                }
            }
            for (k = 0, pl = D_L41_00344C38[0]; k < 10; k++, pl = D_L41_00344C38[k]) {
                if (pl != 0) {
                    s32 slot;

                    m = pl->side;
                    slot = pl->slot;

                    if (D_L41_0036D600.time[m] >= 60.0f && d->held[m] == 0) {
                        cand[m].count++;
                        switch (cand[m].kind) {
                        case 1: {
                            u8 *p = at(d->x, slot);
                            if (*p != 0) {
                                cand[m].good++;
                                cand[m].n[*p]++;
                            }
                            break;
                        }
                        case 2: {
                            u8 *p = at(d->y, slot);
                            if (*p != 0) {
                                cand[m].good++;
                                cand[m].n[*p]++;
                            }
                            break;
                        }
                        case 3: {
                            u8 *p = at(d->z, slot);
                            if (*p != 0) {
                                cand[m].good++;
                                cand[m].n[*p]++;
                            }
                            break;
                        }
                        default: continue;
                        }
                    }
                }
            }
            for (m = 0; m < 2; m++) {
                s32 go = 0;

                if (D_0021DFF0->f28 == 0) {
                    if (D_L41_0036D600.time[m] >= 60.0f) {
                        if (!func_L41_0040F578(obj, m)) go = 1;
                    }
                } else {
                    if (D_L41_0036D600.time[m] >= 60.0f && d->held[m] == 0) {
                        if (!func_L41_0040F778(obj, m)) go = 1;
                    }
                }
                if (go) {
                    s32 best = 0;
                    s32 max = 0;
                    s32 tie = 0;

                    for (j = 0; j < 5; j++) {
                        s32 v = cand[m].n[j];

                        if (v != 0) {
                            if (max < v) {
                                max = v;
                                best = j;
                                tie = 0;
                            } else if (v == max) {
                                tie = 1;
                            }
                        }
                    }
                    if (tie == 1) {
                        s32 num = 0;

                        for (j = 0; j < 5; j++) {
                            if (cand[m].n[j] == max) {
                                list[num++] = j;
                            }
                        }
                        best = list[func_00472560(num)];
                    }
                    if (cand[m].count == cand[m].good) {
                        if (D_0021DFF0->f28 == 0) {
                            if (!func_L41_0040F578(obj, m) && best) {
                                func_L41_0040F5C0(obj, m, cand[m].kind, best);
                            }
                        } else {
                            if (!func_L41_0040F778(obj, m) && best) {
                                func_L41_0040F7C0(obj, m, cand[m].kind, best, D_00172160.now);
                            }
                        }
                    } else if (d->f4 > 0 && d->f4 < D_00172160.now - d->next[m]) {
                        if (best == 0) {
                            best = func_L41_0040F218(cand[m].kind);
                        }
                        if (D_0021DFF0->f28 == 0) {
                            if (!func_L41_0040F578(obj, m) && best) {
                                func_L41_0040F5C0(obj, m, cand[m].kind, best);
                            }
                        } else {
                            if (!func_L41_0040F778(obj, m) && best) {
                                func_L41_0040F7C0(obj, m, cand[m].kind, best, D_00172160.now);
                            }
                        }
                    }
                }
            }
        }
        if ((s8)D_0021DFF0->f28 != 0) {
            s32 *h;

            for (i = 0, h = d->held; i < 2; i++, h++) {
                f32 need = 60.0f;
                s32 unit = 1000;

                if (*h > 0) {
                    if (need <= D_L41_0036D600.time[i]) {
                        s32 elapsed = D_00172160.now - *h;
                        s32 limit = D_0021DFF0->f26 * unit;

                        limit = (f32)limit * func_L41_0040F390(obj, i);
                        if (limit < elapsed) {
                            s32 kind = 0;
                            s32 item = 0;

                            if (d->a[i]) { item = d->a[i]; kind = 1; }
                            if (d->b[i]) { item = d->b[i]; kind = 2; }
                            if (d->c[i]) { item = d->c[i]; kind = 3; }
                            if (!func_L41_0040F578(obj, i) && item) {
                                func_L41_0040F5C0(obj, i, kind, item);
                            }
                        }
                    } else {
                        if (!func_L41_0040F778(obj, i)) {
                            func_L41_0040F7C0(obj, i, 0, 0, 0);
                            *h = 0;
                        }
                    }
                }
            }
        }
    }
    return 0;
}
