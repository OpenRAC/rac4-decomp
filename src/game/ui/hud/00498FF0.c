#include "common.h"

typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
} Type1;

typedef struct {
    u8 f0;
    s32 f4;
    s32 f8;
    Type1 fC[10];
    Type1 *f84[10];
    Type1 *fAC[10];
} Type2;

extern Type2 D_002F3408;

/* Gives an entry a new priority and moves it to its place in the ordered list. */
void func_00498FF0(s32 idx, s32 priority) {
    Type1 *e = &D_002F3408.fC[idx];
    Type1 *o;
    s32 i;
    u8 active;
    s32 lower;
    s32 old;

    old = e->f8;
    active = e->f4;
    if (priority == old) {
        return;
    }
    e->f8 = priority;
    lower = priority < old;
    D_002F3408.f0 = 1;
    for (i = 0; i < D_002F3408.f4; i++) {
        if (D_002F3408.f84[i] == e) {
            break;
        }
    }
    if (lower) {
        for (; i < D_002F3408.f4 - 1; i++) {
            o = D_002F3408.f84[i + 1];
            if ((o->f4 && active && (o->f8 < priority || (priority == o->f8 && idx < o->f0)))
                || (!o->f4 && !active && (o->f8 < priority || (priority == o->f8 && idx < o->f0)))) {
                break;
            }
            if ((o->f4 && e->f4) || (!o->f4 && !e->f4)) {
                D_002F3408.f84[i] = o;
                D_002F3408.f84[i + 1] = e;
            }
        }
    } else {
        for (; i > 0; i--) {
            o = D_002F3408.f84[i - 1];
            if ((o->f4 && active && (priority < o->f8 || (priority == o->f8 && o->f0 < idx)))
                || (!o->f4 && !active && (priority < o->f8 || (priority == o->f8 && o->f0 < idx)))) {
                break;
            }
            if ((o->f4 && e->f4) || (!o->f4 && !e->f4)) {
                D_002F3408.f84[i] = o;
                D_002F3408.f84[i - 1] = e;
            }
        }
    }
}
