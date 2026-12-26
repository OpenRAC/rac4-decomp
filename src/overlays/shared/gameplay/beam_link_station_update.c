#include "common.h"
#include "names/level_02.h"
#include "names/levels.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x3C];
    void (*f3C)(Item *, s32, s32, s32, s32);
} ItemVt;

typedef struct {
    u8 pad0[0xBC];
    s16 class_id;
} Owner;

struct Item {
    u8 pad0[0x14];
    ItemVt *methods;
    u8 pad18[0x3AA - 0x18];
    s16 f3AA;
    u8 pad3AC[0x1EA4 - 0x3AC];
    u8 *f1EA4;
    u8 pad1EA8[0x25CC - 0x1EA8];
    s32 hero_state;
    u8 pad25D0[0x2EF0 - 0x25D0];
    Owner *linked_moby;
};

typedef struct {
    u8 pad0[0x18];
    s32 f18;
} Slot;

typedef struct {
    u8 pad0[0xB8];
    Owner *parent;
} Link;

typedef struct {
    u8 pad0[0x68];
    s32 f68;
    Slot *f6C;
    Link *f70;
    u8 pad74[0x78 - 0x74];
    f32 progress;
    u8 pad7C[0xB0 - 0x7C];
    Item *hero;
} Vars;

typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x30 - 0x21];
    u8 f30;
    u8 pad31[0xAC - 0x31];
    Vars *pvars;
    u8 padB0[0xBE - 0xB0];
    u8 state_flags;
} Obj;

extern s32 func_0044FE60(Obj *);
extern void beam_link_init(Obj *);
extern void beam_link_stretch_parts(Obj *);
extern void moby_set_state_level(Obj *, s32, s32);
extern s32 moby_disable_interaction(Obj *);
extern s32 moby_enable_interaction(Obj *);
extern u8 *moby_array;
extern Item *hero_list[];

static inline s32 first_time(Obj *o) {
    if ((o->state_flags ^ 1) & 1) {
        o->state_flags |= 1;
        return 1;
    }
    return 0;
}

/* Runs a moby that stretches a beam link: it moves a progress value up to 1 and back to 0
   through its states, and holds the hero who is linked to the moby of class 0x23F7. */
void beam_link_station_update(Obj *moby) {
    Vars *vars;

    if (moby->state == 0) {
        beam_link_init(moby);
    }
    vars = moby->pvars;
    switch (moby->state) {
    case 1:
        if (first_time(moby)) {
            moby_enable_interaction(moby);
            moby->f30 = 0;
            vars->f6C->f18 = 1;
        }
        if (func_0044FE60(moby) != 0) {
            moby_set_state_level(moby, 2, -1);
            if (vars->f70->parent != 0 && vars->f70->parent->class_id == 0x23F7) {
                Item **hero_slot = hero_list;
                Item *hero = *hero_slot;
                s32 i;

                for (i = 0; i < 10; i++) {
                    if (hero != 0 && hero->linked_moby == vars->f70->parent) {
                        vars->hero = hero;
                    }
                    hero = *++hero_slot;
                }
            }
        }
        break;
    case 2:
        if (first_time(moby)) {
            moby_disable_interaction(moby);
            vars->f6C->f18 = 1;
        }
        if (vars->hero != 0) {
            vars->hero->f3AA = 2;
        }
        if (func_0044FE60(moby) == 0) {
            moby_set_state_level(moby, 4, -1);
        } else {
            vars->progress += 0.03f;
            if (vars->progress >= 1.0f) {
                vars->progress = 1.0f;
                moby_set_state_level(moby, 3, -1);
            }
        }
        beam_link_stretch_parts(moby);
        break;
    case 3:
        if (first_time(moby)) {
            moby_disable_interaction(moby);
            vars->f6C->f18 = 0;
        }
        if (vars->hero != 0) {
            vars->hero->f3AA = 2;
        }
        if (func_0044FE60(moby) == 0) {
            moby_set_state_level(moby, 4, -1);
            if (vars->hero != 0) {
                vars->hero->f1EA4 = moby_array + (vars->f68 << 8);
                vars->hero->methods->f3C(vars->hero, 0x23, 1, 0, 1);
            }
        }
        beam_link_stretch_parts(moby);
        break;
    case 4:
        if (first_time(moby)) {
            moby_disable_interaction(moby);
            vars->f6C->f18 = 1;
        }
        if (vars->hero != 0) {
            vars->hero->f3AA = 2;
        }
        if (func_0044FE60(moby) != 0) {
            moby_set_state_level(moby, 2, -1);
        } else {
            if (vars->hero != 0) {
                if (vars->hero->hero_state == 0x23) {
                    goto done;
                }
                if (vars->hero->hero_state == 0x24) {
                    goto done;
                }
            }
            vars->progress -= 0.03f;
            if (vars->progress <= 0.0f) {
                vars->progress = 0.0f;
                moby_set_state_level(moby, 1, -1);
                vars->hero = 0;
            }
        }
    done:
        beam_link_stretch_parts(moby);
        break;
    }
}
