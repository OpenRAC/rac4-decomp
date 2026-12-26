/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_04.h"
#include "names/levels.h"

typedef struct Moby {
    u8 pad0[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0x2C - 0x21];
    u8 hit_slot;
    u8 pad2D[0xAC - 0x2D];
    struct ContainerVars *vars;
} Moby;

typedef struct ContainerVars {
    u8 *hit_record;
    s16 burst_timer;
} ContainerVars;

typedef struct {
    u8 pad0[0x3C];
    Moby *target;
} DamageSlot;

typedef struct {
    u8 pad0[0x2CC];
    f32 height_above_ground;
    u8 pad2D0[0x2EC - 0x2D0];
    Moby *f2EC;
} Player;

extern DamageSlot damage_queue[];
extern Player *hero_list[];
extern s32 timer_tick_short(s16 *);
extern void moby_delete(Moby *);
extern f32 rand_range(f32, f32);
extern void moby_set_state(Moby *, s32, s32);
extern u8 *moby_damage_get(Moby *, s32, s32);
extern s32 sound_play_moby(s32, s32, Moby *);
extern void breakable_drop_bolts(Moby *);
extern void effect_spawn_particle_burst(vu0_q, vu0_q, s32, s32, s32, f32, f32, f32);
extern vu0_q moby_get_gravity_direction(Moby *, s32);
extern void moby_spawn_copy(Moby *, s32, s32);

/* The object's own hit record, or NULL. */
static __inline__ u8 *own_hit(Moby *self) {
    if (self->hit_slot == 0xFF || (&damage_queue[0] + self->hit_slot)->target != self) {
        return NULL;
    }
    return moby_damage_get(self, 0x0FFFFFFF, 0);
}

/* Updates a container: it bursts when it is hit, or a second after a player standing on it is nearly still. Bursting
   throws two sprays of debris and drops what it held. */
void breakable_container_update_l04(Moby *self) {
    ContainerVars *vars = self->vars;

    switch (self->state) {
    case 0:
        vars->burst_timer = 60;
    case 1: {
        Player *player;
        s32 i;

        vars->hit_record = own_hit(self);
        if (vars->hit_record != NULL) {
            moby_set_state(self, 3, -1);
            break;
        }
        for (i = 0, player = hero_list[0]; i < 10; player = hero_list[++i]) {
            if (player != NULL && player->f2EC == self && player->height_above_ground < 0.02f) {
                moby_set_state(self, 2, -1);
                break;
            }
        }
        break;
    }
    case 2:
        timer_tick_short(&vars->burst_timer);
        if (vars->burst_timer > 0) {
            vars->hit_record = own_hit(self);
            if (vars->hit_record == NULL) {
                break;
            }
        }
        moby_set_state(self, 3, -1);
        break;
    case 3: {
        vu0_q way;
        f32 length;

        way = moby_get_gravity_direction(self, 1);
        length = rand_range(1.0f / 30.0f, 2.0f / 30.0f);
        way = vu0_resize_at(&way, length);
        effect_spawn_particle_burst(self->position, way, 10, 0x80108010, 0, 0.0066666673f, 0.99f, 1.0196999f);
        length = rand_range(0.0625f, 0.10833334f);
        way = vu0_resize_at(&way, length);
        effect_spawn_particle_burst(self->position, way, 10, 0x80108010, 0, 0.008333334f, 0.99f, 1.0098f);
        breakable_drop_bolts(self);
        moby_spawn_copy(self, 0x273B, 0);
        sound_play_moby(0, 0, self);
        moby_delete(self);
        break;
    }
    }
}
