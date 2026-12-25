/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[4];
    u32 color;
    u8 spin;
    u8 pad9;
    s16 life;
    u32 endColor;
    vu0_q head;
    vu0_q end;
    vu0_q velocity;
} Spark;

extern s32 timer_tick_short(s16 *);
extern void particle_free(Spark *);

/* Moves a spark under drag and gravity, stretches its tail behind it and fades both ends out. */
void particle_update_drag_spark(Spark *particle) {
    vu0_q head;
    vu0_q vel;
    vu0_q a, b, c;
    vu0_q tail;
    f32 drag;
    f32 tail_length;

    if (timer_tick_short(&particle->life)) {
        particle_free(particle);
    } else {
        vel = particle->velocity;
        head = vu0_add_xyz(particle->head, vel);
        particle->head = head;
        drag = vu0_lane_w(particle->end);
        tail_length = 2.0f;
        if (drag != 0.99f) {
            tail_length = 3.0f;
        }
        a = vu0_scale_x(vel, vu0_float_here(drag));
        particle->velocity = a;
        b = vu0_scale_y(a, vu0_float_here(drag));
        particle->velocity = b;
        c = vu0_sub_z(b, vu0_float_here(vec_w(b)));
        particle->velocity = c;
        tail = vu0_sub_xyz(head, vu0_scale_xyz(c, vu0_float_here(tail_length)));
        particle->end = tail;
        particle->end = vu0_set_w(tail, vu0_w_float(drag));
        if (particle->life < particle->spin) {
            f32 t = (f32)particle->life / (f32)particle->spin;
            u32 end = particle->endColor;
            u32 rgb = particle->color;
            u32 alpha;

            alpha = (s32)(t * 128.0f) << 24;
            particle->color = alpha | (rgb & 0xFFFFFF);
            alpha = (s32)(t * 96.0f) << 24;
            particle->endColor = alpha | (end & 0xFFFFFF);
        }
    }
}
