#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Class {
    u8 pad00[0x10];
    s32 collision;
    u8 pad14[0x30];
    u16 moby_flags;
} Class;

typedef struct Moby {
    u8 pad00[0x24];
    Class *class_data;
    u8 pad28[0xC];
    u16 mode_bits;
    u8 pad36[0x31];
    u8 f67;
    u8 pad68[0x30];
    s32 collision;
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
    f32 progress;
    s32 team_index;
    s32 f8;
    u8 padC[0x10];
    f32 f1C;
} Side;

typedef struct Lamp {
    u8 pad00[0xC];
    f32 lamp_progress;
} Lamp;

typedef struct Vars {
    f32 progress;
    u8 pad04[8];
    Moby *capture_point;
    u8 pad10[0x10];
    Moby *lamp;
    u8 pad24[0x294];
    s32 first_linked_index;
    s32 door_index;
    u8 pad2C0[0x10];
    s32 f2D0;
    s32 f2D4;
    u8 pad2D8[0xC];
    u8 team;
    u8 pad2E5[2];
    u8 is_home_point;
    u8 pad2E8[0x10];
    s32 second_linked_index;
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
extern Tbl match_state;

extern void node_show(Moby *, s32);
extern void *class_vtable_get(s32 object_class, s32 selector, s32 unused);
extern void *vehicle_find_by_moby(int a);

/* Makes a hidden moby visible and solid again. */
static inline void reset_flags(Moby *m) {
    m->mode_bits &= 0xFFBE;
    m->mode_bits |= m->class_data->moby_flags & 0x1000;
    m->collision = m->class_data->collision;
}

/* Shows the node and sets its capture point, lamp, linked objects and class handlers to match
   the current owning team. */
void node_restore_state(Moby *node) {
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

    if (pvars->is_home_point == 0) {
        node_show(node, 0);
        if (match_rules->f0D != 0) {
            for (i = 0; i < 2; i++) {
                idx = i == 0 ? pvars->first_linked_index : pvars->second_linked_index;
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
    node_show(node, 0);
    if (pvars->capture_point != NULL && (side = pvars->capture_point->pvars) != NULL) {
        side->progress = pvars->progress;
        side->f1C = pvars->progress;
        side->team_index = side->f8 = pvars->team;
    }
    if (pvars->lamp != NULL && (lamp = pvars->lamp->pvars) != NULL) {
        lamp->lamp_progress = 1.0f;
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
    if (pvars->door_index != -1) {
        door = moby_array + pvars->door_index;
        if (door->f67 == 8) {
            door->f67 = 7;
            other = vehicle_find_by_moby((int)door);
            if (other != NULL) {
                other->f2D0 = 1;
            }
        }
    }
    if (match_rules->f0D != 0) {
        for (i = 0; i < 2; i++) {
            idx = i == 0 ? pvars->first_linked_index : pvars->second_linked_index;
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
        match_state.a594[pvars->team] = 1;
        match_state.a5A8[pvars->team] = 1;
    }
}
