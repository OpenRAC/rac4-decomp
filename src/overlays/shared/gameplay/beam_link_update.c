#include "common.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct Hero Hero;
typedef struct {
    u8 pad[0x3C];
    void (*notify)(Hero *, s32, s32, s32, s32);
} ActorOps;
typedef struct {
    u8 pad[0xBC];
    s16 type;
} Target;
struct Hero {
    u8 pad[0x14];
    ActorOps *methods;
    u8 pad18[0x392];
    s16 mode;
    u8 pad3AC[0x1AF8];
    s32 f1EA4;
    u8 pad1EA8[0x724];
    s32 action;
    u8 pad25D0[0x920];
    Target *target;
};
typedef struct { u8 pad[0x18]; s32 enabled; } Control;
typedef struct { u8 pad[0xB8]; Target *target; } Link;
typedef struct {
    u8 pad[0x68];
    s32 index;
    Control *control;
    Link *link;
    u8 pad74[4];
    f32 strength;
    u8 pad7C[0x34];
    Hero *actor;
} State;
typedef struct {
    u8 pad[0x20];
    u8 state;
    u8 pad21[15];
    u8 update_distance;
    u8 pad31[0x7B];
    State *vars;
    u8 padB0[14];
    u8 flags;
} Moby;

extern Hero *hero_pointers[];
extern s32 moby_array;
extern void beam_link_init(Moby *);
extern void moby_enable_interaction(Moby *);
extern s32 moby_disable_interaction(Moby *);
extern void beam_link_stretch_parts(Moby *);
extern s32 effect_has_owner(Moby *);
extern void moby_set_state(Moby *, s32, s32);

/* Sets bit 0 of the flags and returns 1 the first time; returns 0 afterwards. */
static inline s32 enter(Moby *o) {
    if ((o->flags ^ 1) & 1) {
        o->flags |= 1;
        return 1;
    }
    return 0;
}

/* State machine of a beam link: waits, stretches the beam out, holds it on a linked actor and
   draws it back. The progress goes from 0 to 1 in steps of 0.03. */
void beam_link_update(Moby *moby) {
    State *vars;
    s32 i;

    if (moby->state == 0) beam_link_init(moby);
    vars = moby->vars;
    switch (moby->state) {
    case 1:
        if (enter(moby)) {
            moby_enable_interaction(moby);
            moby->update_distance = 0;
            vars->control->enabled = 1;
        }
        if (effect_has_owner(moby)) {
            moby_set_state(moby, 2, -1);
            if (vars->link->target && vars->link->target->type == 0x23F7) {
                Hero **p = hero_pointers;
                Hero *a = *p;
                for (i = 0; i < 10; i++) {
                    if (a && a->target == vars->link->target) vars->actor = a;
                    /* Retail preloads the next slot even on the last iteration. */
                    a = *++p;
                }
            }
        }
        break;
    case 2:
        if (enter(moby)) {
            moby_disable_interaction(moby);
            vars->control->enabled = 1;
        }
        if (vars->actor) vars->actor->mode = 2;
        if (!effect_has_owner(moby)) {
            moby_set_state(moby, 4, -1);
        } else {
            vars->strength += 0.03f;
            if (vars->strength >= 1.0f) {
                vars->strength = 1.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        beam_link_stretch_parts(moby);
        break;
    case 3:
        if (enter(moby)) {
            moby_disable_interaction(moby);
            vars->control->enabled = 0;
        }
        if (vars->actor) vars->actor->mode = 2;
        if (!effect_has_owner(moby)) {
            moby_set_state(moby, 4, -1);
            if (vars->actor) {
                vars->actor->f1EA4 = moby_array + (vars->index << 8);
                vars->actor->methods->notify(vars->actor, 0x23, 1, 0, 1);
            }
        }
        beam_link_stretch_parts(moby);
        break;
    case 4:
        if (enter(moby)) {
            moby_disable_interaction(moby);
            vars->control->enabled = 1;
        }
        if (vars->actor) vars->actor->mode = 2;
        if (effect_has_owner(moby)) {
            moby_set_state(moby, 2, -1);
        } else {
            if (vars->actor) {
                if (vars->actor->action == 0x23) goto update;
                if (vars->actor->action == 0x24) goto update;
            }
            vars->strength -= 0.03f;
            if (vars->strength <= 0.0f) {
                vars->strength = 0.0f;
                moby_set_state(moby, 1, -1);
                vars->actor = 0;
            }
        }
update:
        beam_link_stretch_parts(moby);
        break;
    }
}
