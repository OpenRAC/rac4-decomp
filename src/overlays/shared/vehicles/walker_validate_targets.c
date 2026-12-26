/* cflags: @divpad -mvu0-use-vf0-vf4 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x10];
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u64 f30;
    u8 pad38[0x60];
    s32 collision;
    u8 pad9C[0x20];
    s16 class_id;
} Moby;

typedef struct {
    u32 id;
    u8 pad04[0x2E1C];
    f32 health;
} Hero;

typedef struct {
    u8 pad000[0x2F1];
    u8 target_slots;
    u8 pad2F2[0x32];
    f32 gunner_yaw;
    f32 gunner_pitch;
    u8 pad32C[0x4C];
    Moby *targets[6];
} Vars;

extern Hero *moby_get_guber(Moby *);
extern vu0_q vector_from_angles(void *, f32, f32, f32);
extern s32 multiplayer_match_mode;
extern u32 guber_uid_type_shift;
extern u32 guber_uid_type_mask;
extern s32 D_002239D0[2];

/* A vector scaled to length 1; a zero vector stays zero. */
static __inline__ vu0_q unit_of(vu0_q v) {
    vu0_q r, *p = &r;

    r = v;
    vu0_normalize(p);
    return r;
}

/* The scalar product of two vectors. */
static __inline__ f32 dot(vu0_q a, vu0_q b) {
    vu0_q saved[1];
    s32 acc;
    vu0_q sum = vu0_sum_acc(vu0_mul(a, b), vu0_ones(), acc);

    saved[0] = sum;
    return vu0_read_x(sum);
}

/* The player that owns the object, 0 for none. */
static __inline__ Hero *player_of(Moby *moby) {
    Hero *object = moby_get_guber(moby);
    Hero *player = 0;

    if (object != 0) {
        player = ((object->id & guber_uid_type_mask) >> guber_uid_type_shift) == 0 ? object : 0;
    }
    return player;
}

/* Drops the targets of a turret that are dead, too far away or outside its view, and as many more as it has above the
   number that its flags allow. */
void walker_validate_targets(Moby *moby, Vars *vars) {
    Moby **targets = vars->targets;
    s32 i, count = 0, slot_count = 0;

    for (i = 0; i < 6; i++) {
        Moby *target = vars->targets[i];
        Hero *player;
        register vu0_q offset __asm__("vf2"); /* FAKEMATCH: a pin; global-alloc gives the shorter-lived product $vf2 first and the offset $vf3, in 380 other wordings too. */
        vu0_q way, origin;

        slot_count += (vars->target_slots >> i) & 1;
        if (target == 0) {
            continue;
        }
        player = player_of(target);
        if (multiplayer_match_mode == 1 && player != 0) {
            if (player->health <= 0.0f) {
                continue;
            }
        } else if (target == 0 || target->state == 0xFE || target->state == 0xFD || (target->f30 & 0x2000200000000ULL) == 0x200000000ULL ||
                   (target->collision == 0 && target->class_id != 0x210D)) {
            targets[i] = 0;
            continue;
        }
        offset = vu0_sub_xyz(target->position, moby->position);
        if (dot(offset, offset) > 4096.0f) {
            targets[i] = 0;
            continue;
        }
        way = unit_of(offset);
        if (dot(way, vector_from_angles(D_002239D0, 1.0f, vars->gunner_yaw, vars->gunner_pitch)) < 0.4f) {
            targets[i] = 0;
        } else {
            count++;
        }
    }
    for (i = 0; slot_count < count && i < 6; i++) {
        if (targets[i] != 0) {
            targets[i] = 0;
            count--;
        }
    }
}
