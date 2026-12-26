/* cflags: -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad0[0x20];
    vu0_q position;
    vu0_q velocity;
    vu0_q acceleration;
} ChainPiece;

typedef struct {
    u8 pad0[0x1F0];
    s32 piece_count;
    u8 pad1F4[8];
    f32 drag;
} ChainGroup;

typedef struct {
    u8 pad0[0xAC];
    void *vars;
} ChainOwnerMoby;

/* Moves the pieces of the three groups one step, with gravity and drag. */
void rocket_chain_step_pieces_l08(ChainOwnerMoby *o) {
    u8 *vars = o->vars;
    s32 i;
    s32 j;

    for (i = 0; i < 3; i++) {
        for (j = 0; j < ((ChainGroup *)(vars + i * 0x1E0))->piece_count; j++) {
            ChainPiece *p = (ChainPiece *)(vars + i * 0x1E0 + j * 0x50);

            p->velocity = vu0_add_xyz(p->velocity, vu0_add_z(p->acceleration, vu0_const_x(0xBB807358)));
            p->position = vu0_add_xyz(p->position, p->velocity);
            p->velocity = vu0_scale_xyz(p->velocity, vu0_load_x(((ChainGroup *)(vars + i * 0x1E0))->drag));
        }
    }
}
