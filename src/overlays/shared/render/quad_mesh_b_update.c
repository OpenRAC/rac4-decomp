/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"
typedef struct {
    u8 pad[0x20];
    u8 initialized;
    u8 gap[0x9f];
    vu0_q basis[3];
} Object;
extern void *draw_callbacks_l01;
extern void quad_mesh_b_draw(Object *);
extern void callback_list_append(void **, void (*)(Object *), Object *);
/* Update of the second quad mesh object: sets its three axes to the identity once, then queues
   its draw callback every call. */
void quad_mesh_b_update(Object *moby)
{
    /* The 32-byte frame saves ra at +0x10, leaving a quadword for the basis update. */
    vu0_q scratch[1];
    if (!moby->initialized) {
        vu0_q *m = moby->basis;
        vu0_q z = vu0_rotated_axis();
        vu0_q y = vu0_rotate_lanes(z);
        m[2] = z;
        m[1] = y;
        m[0] = vu0_rotate_lanes(y);
        moby->initialized = 1;
    }
    callback_list_append(&draw_callbacks_l01, quad_mesh_b_draw, moby);
}
