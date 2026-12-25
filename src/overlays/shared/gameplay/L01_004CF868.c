#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} Class;

typedef struct Moby {
    u8 pad00[0x24];
    Class *f24;
    u8 pad28[0xC];
    u16 mode_bits;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 f98;
    u8 pad9C[0x10];
    void *pvars;
    u8 padB0[0xC];
    s16 class_id;
    u8 padBE[0x42];
} Moby;

typedef struct Handler {
    u8 pad00[4];
    void (*f4)(Moby *);
    void (*f8)(Moby *);
} Handler;

typedef struct Side {
    f32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10];
    f32 f1C;
} Side;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 fC;
} Lamp;

typedef struct Vars {
    f32 progress;
    u8 pad04[8];
    Moby *capture_point;
    u8 pad10[0x10];
    Moby *lamp;
    u8 pad24[0x294];
    s32 f2B8;
    s32 f2BC;
    u8 pad2C0[0x10];
    s32 f2D0;
    s32 f2D4;
    u8 pad2D8[0xC];
    u8 team;
    u8 pad2E5[2];
    u8 f2E7;
    u8 pad2E8[0x10];
    s32 f2F8;
} Vars;

typedef struct Opts {
    u8 pad00[0xD];
    s8 f0D;
    u8 pad0E[0x12];
    u8 f20;
} Opts;

typedef struct Tbl {
    u8 pad00[0x594];
    u8 a594[0x14];
    u8 a5A8[0x14];
} Tbl;

extern Opts *match_rules;
extern Moby *moby_array;
extern Tbl D_0038EAC0;

extern void func_L01_004CF340(Moby *, s32);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern void *func_L01_006AE9E8(int a);

/* Makes a hidden moby visible and solid again. */
static inline void reset_flags(Moby *m) {
    m->mode_bits &= 0xFFBE;
    m->mode_bits |= m->f24->f44 & 0x1000;
    m->f98 = m->f24->f10;
}

/* Shows the node and sets its capture point, lamp, linked objects and class handlers to match
   the current owning team. */
void func_L01_004CF868(Moby *node) {
    Vars *pvars = node->pvars;
    Moby *m;
    Handler *h;
    Handler *hook;
    Side *side;
    Lamp *lamp;
    Vars *other;
    Moby *door;
    s32 idx;
    s32 i;

    if (pvars->f2E7 == 0) {
        func_L01_004CF340(node, 0);
        if (match_rules->f0D != 0) {
            for (i = 0; i < 2; i++) {
                idx = i == 0 ? pvars->f2B8 : pvars->f2F8;
                if (idx != -1) {
                    m = moby_array + idx;
                    if (m != NULL) {
                        hook = class_vtable_get(m->class_id, 7, 0xC);
                        if (hook != NULL) {
                            hook->f8(m);
                        }
                        reset_flags(m);
                    }
                }
            }
        }
        return;
    }
    pvars->progress = pvars->team == 0 ? -1.0f : 1.0f;
    func_L01_004CF340(node, 0);
    if (pvars->capture_point != NULL && (side = pvars->capture_point->pvars) != NULL) {
        side->f0 = pvars->progress;
        side->f1C = pvars->progress;
        side->f4 = side->f8 = pvars->team;
    }
    if (pvars->lamp != NULL && (lamp = pvars->lamp->pvars) != NULL) {
        lamp->fC = 1.0f;
    }
    if (match_rules->f20 == 0) {
        if (pvars->f2D4 != -1) {
            Moby *p = moby_array + pvars->f2D4;

            reset_flags(p);
        }
    }
    if (pvars->f2D0 != -1) {
        Moby *p = moby_array + pvars->f2D0;

        reset_flags(p);
    }
    if (pvars->f2BC != -1) {
        door = moby_array + pvars->f2BC;
        if (door->f67 == 8) {
            door->f67 = 7;
            other = func_L01_006AE9E8((int)door);
            if (other != NULL) {
                other->f2D0 = 1;
            }
        }
    }
    if (match_rules->f0D != 0) {
        for (i = 0; i < 2; i++) {
            idx = i == 0 ? pvars->f2B8 : pvars->f2F8;
            if (idx != -1) {
                m = moby_array + idx;
                if (m != NULL) {
                    h = class_vtable_get(m->class_id, 7, 0xC);
                    if (h != NULL && pvars->team != 10) {
                        h->f4(m);
                    }
                    reset_flags(m);
                }
            }
        }
    }
    if (pvars->team != 10) {
        D_0038EAC0.a594[pvars->team] = 1;
        D_0038EAC0.a5A8[pvars->team] = 1;
    }
}
