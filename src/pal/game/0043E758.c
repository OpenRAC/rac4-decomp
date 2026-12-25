#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q *scratch;
    s16 timer, index;
    u8 pad38[0x20];
    u8 count;
    u8 pad59[3];
    u8 done, mode;
} State;

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 pad20[0xAC - 0x20];
    State *state;
} Object;

extern void func_0047B420(Object *);
extern s32 func_00440160(Object *, vu0_q *, s32);
extern void moby_get_bangle_points(Object *, vu0_q *, vu0_q *, s32);
extern s32 func_0043E950(Object *);
extern s32 timer_tick_short(s16 *);
extern s32 func_0043E908(void *);
extern s32 func_0043E910(void *);
extern s32 func_0043EB28(Object *);
extern s32 current_level;

/* Run the selected update and end the effect outside the world bounds. */
s32 func_0043E758(Object *object)
{
    State *state = object->state;
    s32 done = 0;
    vu0_q pos;
    s32 outside;

    func_0047B420(object);
    switch (state->mode) {
    case 0:
    case 2: {
        vu0_q scratch[32];
        vu0_q extra;
        s32 i;

        /* Retail counts down over the 32 slots without writing them. */
        for (i = 31; i != -1; --i) {
        }
        if (!state->mode)
            state->count = func_00440160(object, scratch, 32);
        else
            moby_get_bangle_points(object, &extra, scratch, state->index);
        state->scratch = scratch;
        done = func_0043E950(object);
        if (current_level != 0x256B && current_level != 0x256C) {
            if (state->done || timer_tick_short(&state->timer))
                done = 1;
        }
        state->scratch = 0;
        break;
    }
    case 4:
        done = func_0043E908(object);
        break;
    case 5:
        done = func_0043E910(object);
        break;
    case 1:
    case 3:
        done = func_0043EB28(object);
        if (timer_tick_short(&state->timer))
            done = 1;
        break;
    }
    pos = object->position;
    outside = vec_x(pos) < 2.0f || vec_x(pos) > 1021.0f ||
              vec_y(pos) < 2.0f || vec_y(pos) > 1021.0f ||
              vec_z(pos) < 2.0f || vec_z(pos) > 1021.0f;
    return outside ? 1 : done;
}
