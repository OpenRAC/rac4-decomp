#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct Actor Actor;
typedef struct {
    u8 pad[0x3C];
    void (*notify)(Actor *, s32, s32, s32, s32);
} ActorOps;
typedef struct {
    u8 pad[0xBC];
    s16 type;
} Target;
struct Actor {
    u8 pad[0x14];
    ActorOps *ops;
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
    Actor *actor;
} State;
typedef struct {
    u8 pad[0x20];
    u8 state;
    u8 pad21[15];
    u8 f30;
    u8 pad31[0x7B];
    State *data;
    u8 padB0[14];
    u8 flags;
} Obj;

extern Actor *hero_pointers[];
extern s32 moby_array;
extern void func_L01_0043B938(Obj *);
extern void func_L01_005A4680(Obj *);
extern s32 func_L01_005A4648(Obj *);
extern void func_L01_0043BB38(Obj *);
extern s32 func_004259E0(Obj *);
extern void moby_set_state(Obj *, s32, s32);

/* Sets bit 0 of the flags and returns 1 the first time; returns 0 afterwards. */
static inline s32 enter(Obj *o) {
    if ((o->flags ^ 1) & 1) {
        o->flags |= 1;
        return 1;
    }
    return 0;
}

/* State machine of a beam link: waits, stretches the beam out, holds it on a linked actor and
   draws it back. The progress goes from 0 to 1 in steps of 0.03. */
void func_L01_0043B5A0(Obj *moby) {
    State *vars;
    s32 i;

    if (moby->state == 0) func_L01_0043B938(moby);
    vars = moby->data;
    switch (moby->state) {
    case 1:
        if (enter(moby)) {
            func_L01_005A4680(moby);
            moby->f30 = 0;
            vars->control->enabled = 1;
        }
        if (func_004259E0(moby)) {
            moby_set_state(moby, 2, -1);
            if (vars->link->target && vars->link->target->type == 0x23F7) {
                Actor **p = hero_pointers;
                Actor *a = *p;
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
            func_L01_005A4648(moby);
            vars->control->enabled = 1;
        }
        if (vars->actor) vars->actor->mode = 2;
        if (!func_004259E0(moby)) {
            moby_set_state(moby, 4, -1);
        } else {
            vars->strength += 0.03f;
            if (vars->strength >= 1.0f) {
                vars->strength = 1.0f;
                moby_set_state(moby, 3, -1);
            }
        }
        func_L01_0043BB38(moby);
        break;
    case 3:
        if (enter(moby)) {
            func_L01_005A4648(moby);
            vars->control->enabled = 0;
        }
        if (vars->actor) vars->actor->mode = 2;
        if (!func_004259E0(moby)) {
            moby_set_state(moby, 4, -1);
            if (vars->actor) {
                vars->actor->f1EA4 = moby_array + (vars->index << 8);
                vars->actor->ops->notify(vars->actor, 0x23, 1, 0, 1);
            }
        }
        func_L01_0043BB38(moby);
        break;
    case 4:
        if (enter(moby)) {
            func_L01_005A4648(moby);
            vars->control->enabled = 1;
        }
        if (vars->actor) vars->actor->mode = 2;
        if (func_004259E0(moby)) {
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
        func_L01_0043BB38(moby);
        break;
    }
}
