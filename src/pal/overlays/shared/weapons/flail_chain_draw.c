/* cflags: @divpad -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
} Endpoint;

typedef struct {
    vu0_q points[20];
    u8 pad140[0x33C - 0x140];
    Endpoint *end;
} PathData;

typedef struct {
    u8 pad00[0x20];
    u8 mode;
    u8 pad21[2];
    u8 active;
    u8 pad24[0x34 - 0x24];
    u16 flags;
    u8 pad36[0x6A - 0x36];
    u16 timer;
    u8 pad6C[0xAC - 0x6C];
    PathData *data;
} PathObject;

s32 flail_transition_frames_l01 = 25;

extern void flail_chain_draw_segment(PathObject *object, vu0_q start, vu0_q end);

/* Connect the twenty points and skip a coincident final endpoint. */
void flail_chain_draw(void *arg)
{
    PathObject *object = arg;
    vu0_q scratch[2], ones, delta;
    PathData *data;
    vu0_q *next;
    s32 i;

    if (!object || object->mode == 254 || object->mode == 253)
        return;
    if ((object->flags & 1) || !object->active)
        return;
    if (object->mode == 1 && (flail_transition_frames_l01 * 5 + 2) / 6 < object->timer)
        return;

    data = object->data;
    ones = vu0_ones();
    next = &data->points[1];
    for (i = 18; i >= 0; i--, next++)
        flail_chain_draw_segment(object, next[-1], next[0]);

    delta = vu0_sub_xyz(data->points[19], data->end->position);
    do {
        delta = vu0_square(delta);
        delta = vu0_reduce_xyz(delta, ones);
    } while (0);
    scratch[1] = vu0_sqrt_x(&scratch[0], delta);
    if (vu0_read_x(scratch[1]) > 0.01f)
        flail_chain_draw_segment(object, data->points[19], data->end->position);
}
