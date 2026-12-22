/* cflags: -mvu0-use-vf0-vf7 */
#include "common.h"
#include "vu0.h"

typedef struct Moby {
    u8 p0[0x10];
    vu0_q position;
    u8 p20[0x8C];
    struct MoveState *state;
} Moby;
typedef struct MoveState {
    vu0_q velocity;
    s16 lifetime;
} MoveState;
typedef struct CallbackNode CallbackNode;
extern CallbackNode *D_00222898;
extern void func_L05_004F3C58(void *);
extern s32 func_00453508(s16 *);
extern void func_004742D8(Moby *, vu0_q, s32, s32, s32, s32, f32, f32, f32);
extern void func_0046BDD0(Moby *);
extern void func_004493E8(CallbackNode **, void (*)(void *), void *);

void func_L05_004F3BC0(Moby *actor)
{
    MoveState *state = actor->state;
    actor->position = vu0_add_xyz(actor->position, state->velocity);
    if (func_00453508(&state->lifetime)) {
        func_004742D8(actor, actor->position, 1, 0, 1, 0, 0.5f, 1.0f, 1.0f);
        func_0046BDD0(actor);
    } else {
        func_004493E8(&D_00222898, func_L05_004F3C58, actor);
    }
}
