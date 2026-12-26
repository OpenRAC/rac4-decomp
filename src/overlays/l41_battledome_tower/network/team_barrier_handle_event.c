#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_41.h"
#include "names/levels.h"

typedef struct {
    s32 flags;
    s32 pad4;
    s32 owner;
} Buffer;

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x8C];
    void *vars;
    u8 padB0[0x48];
    f32 fF8;
} Moby;

typedef struct {
    s32 owner;
    u8 pad4[0x14];
    f32 height;
} Vars;

typedef struct { u8 f; } Flag;

extern s32 *local_net_id_pointer[1];
extern void guber_event_read(void *, void *, s32);
extern void team_barrier_init(void *);
extern void moby_update_bounds(void *);

static __inline__ s32 is_own(Buffer *b) {
    Flag r;

    r.f = 0;
    if (b != 0) {
        r.f = b->owner == *local_net_id_pointer[0];
    }
    return r.f;
}


/* Sets an object up from a received message. */
void team_barrier_handle_event(Moby *moby, Buffer *message) {
    Vars *vars = moby->vars;

    if (is_own(message)) {
        if ((message->flags & 0xF) == 0) {
            f32 place[3];
            f32 size;
            s32 owner;
            f32 height, y;
            vu0_q xy;

            guber_event_read(message, place, 0xC);
            guber_event_read(message, &size, 4);
            guber_event_read(message, &owner, 4);
            guber_event_read(message, &height, 4);
            team_barrier_init(moby);
            y = place[1];
            xy = vu0_pair_mixed(place[0], y);
            moby->position = vu0_join(xy, vu0_z_and_zero(place[2]));
            moby->fF8 = size;
            vars->owner = owner;
            vars->height = height;
            moby_update_bounds(moby);
        }
    }
}
