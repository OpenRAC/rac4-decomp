/* cflags: @stackargs */
#include "common.h"
#include "stack_args.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x44];
    s32 team;
} Vars;

typedef struct Obj Obj;

struct Obj {
    u8 pad0[0xA8];
    void (*handler)(Obj *);
    Vars *vars;
};

extern Obj *explosive_shot_spawn(s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void explosive_shot_emitter_update(Obj *);

Obj *explosive_shot_launch(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 value) STACK_ARGS;

/* Creates the object, then installs its handler and value. */
Obj *explosive_shot_launch(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, s32 h, s32 team) {
    Obj *shot = explosive_shot_spawn(a, b, c, d, e, 1, g, h, team);
    if (shot == NULL)
        return NULL;
    shot->handler = explosive_shot_emitter_update;
    shot->vars->team = team;
    return shot;
}
