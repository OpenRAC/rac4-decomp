/* cflags: @divpad -mvu0-use-vf0-vf5 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct Moby {
    u8 pad00[0x38];
    s32 f38;
    s32 f3C;
    u8 pad40[0xBC - 0x40];
    s16 kind;
    u8 padBE[0xC0 - 0xBE];
    vu0_q basis[3];
    u8 padF0[0x100 - 0xF0];
} Moby;

typedef struct {
    u8 pad0000[0x40];
    vu0_q forward;
    u8 pad0050[0xA0 - 0x50];
    vu0_q position;
    f32 angle[4];
    u8 pad00C0[0x1970 - 0xC0];
    u8 camera[0x1AFC - 0x1970];
    f32 reach;
    u8 pad1B00[0x2670 - 0x1B00];
    u8 f2670;
    u8 pad2671[0x2EF0 - 0x2671];
    Moby *moby;
} Player;

typedef struct {
    s32 valid;
    u8 pad04[0x10 - 4];
    vu0_q position;
    vu0_q angle;
    s32 f30;
    s32 f34;
    s32 reverb_depth;
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 red;
    u8 green;
    u8 blue;
    f32 near_distance;
    f32 far_distance;
    f32 near_strength;
    f32 far_strength;
    s32 character;
    u8 pad58[0x464 - 0x58];
    s32 f464;
    s32 chunk;
} Checkpoint;

typedef struct {
    u8 pad00[0x40];
    u8 reverb_type;
    u8 reverb_delay;
    u8 reverb_feedback;
    u8 reverb_dirty;
    u8 pad44[0x2AC - 0x44];
    s32 reverb_depth;
} SoundSlots;

typedef struct {
    u8 pad00[0x48];
    s16 f48;
} SoundStream;

extern void fill_words(void *, s32, s32);
extern void copy_aligned(void *, const void *, u32);
extern void chunk_switch(s32, s32);
extern void moby_update_bounds(Moby *);
extern void camera_reset(s32, s32);
extern void checkpoint_apply_moby_patches(void);
extern void camera_place_at_heading(void *, vu0_q *, f32, f32);
typedef struct {
    vu0_q q;
} Vector;

extern Player *hero_by_player[];
extern Checkpoint saved_checkpoint;
extern Checkpoint working_checkpoint;
extern SoundSlots sound_system;
extern SoundStream music_state;
extern s32 chunk_state[];
extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_distance;
extern f32 level_fog_far_distance;
extern f32 level_fog_near_value;
extern f32 level_fog_far_value;
extern Moby *moby_array;
extern Moby *moby_pool_end;

static __inline__ void euler_basis(Moby *part, const f32 *angle) {
    f32 sc[2];
    s32 vf15;
    f32 sx, cx, sy, cy, sz, cz, sxsy, cxsy;

    vu0_sin_cos(angle[0], sc, vf15);
    sx = sc[0];
    cx = sc[1];
    vu0_sin_cos(angle[1], sc, vf15);
    sy = sc[0];
    cy = sc[1];
    vu0_sin_cos(angle[2], sc, vf15);
    sz = sc[0];
    cz = sc[1];
    sxsy = sx * sy;
    cxsy = cx * sy;
    part->basis[0] = vu0_join(vu0_quad_floats(cy * cz, cy * sz), vu0_z_and_zero(-sy));
    part->basis[1] = vu0_join(vu0_quad_floats(cz * sxsy - cx * sz, cx * cz + sxsy * sz), vu0_z_and_zero(cy * sx));
    part->basis[2] = vu0_join(vu0_quad_floats(cxsy * cz + sx * sz, -cz * sx + cxsy * sz), vu0_z_and_zero(cx * cy));
}

static __inline__ void copy_quad(vu0_q *to, const vu0_q *from) {
    to[0] = from[0];
    to[1] = from[1];
}

/* Restores the saved checkpoint: player positions and settings, fog, reverb and level chunk,
   then poses the player mobys and resets their cameras. Without a saved checkpoint it only
   clears the working copy. */
void checkpoint_restore_level(void) {
    Vector target;
    Player *player;
    Moby *moby;
    s32 character;
    s32 i;

    for (i = 0, player = hero_by_player[0]; i < 10; i++, player = hero_by_player[i]) {
        if (player != 0) {
            player->f2670 = 0xF;
        }
    }
    if (saved_checkpoint.valid == 0) {
        fill_words(&working_checkpoint, 0, 0x470);
        return;
    }
    copy_aligned(&working_checkpoint, &saved_checkpoint, 0x470);
    for (i = 0, player = hero_by_player[0]; i < 10; i++, player = hero_by_player[i]) {
        if (player != 0) {
            copy_quad(&player->position, &saved_checkpoint.position);
            player->moby->f38 = saved_checkpoint.f30;
            player->moby->f3C = saved_checkpoint.f34;
        }
    }
    sound_system.reverb_depth = saved_checkpoint.reverb_depth;
    sound_system.reverb_type = saved_checkpoint.reverb_type;
    sound_system.reverb_delay = saved_checkpoint.reverb_delay;
    sound_system.reverb_feedback = saved_checkpoint.reverb_feedback;
    sound_system.reverb_dirty |= 7;
    music_state.f48 = saved_checkpoint.f464;
    if (chunk_state[0] != saved_checkpoint.chunk) {
        chunk_switch(saved_checkpoint.chunk, saved_checkpoint.f464);
    }
    level_fog_red = saved_checkpoint.red;
    level_fog_green = saved_checkpoint.green;
    level_fog_blue = saved_checkpoint.blue;
    level_fog_near_distance = saved_checkpoint.near_distance;
    level_fog_far_distance = saved_checkpoint.far_distance;
    level_fog_near_value = saved_checkpoint.near_strength;
    level_fog_far_value = saved_checkpoint.far_strength;
    character = saved_checkpoint.character;
    if (character != 0 && character != 3) {
        s32 kind = 0;

        switch (character) {
        case 1:
            kind = 0x57;
            break;
        case 2:
            kind = 0x1A3;
            break;
        default:
            break;
        }
        for (moby = moby_array; moby < moby_pool_end; moby++) {
            if (moby->kind == kind) {
                break;
            }
        }
    }
    for (i = 0, player = hero_by_player[0]; i < 10; i++, player = hero_by_player[i]) {
        if (player != 0) {
            moby_update_bounds(player->moby);
            euler_basis(player->moby, player->angle);
            camera_reset(i, 1);
        }
    }
    checkpoint_apply_moby_patches();
    for (i = 0, player = hero_by_player[0]; i < 10; i++, player = hero_by_player[i]) {
        if (player != 0) {
            target.q = vu0_resize_copy(player->forward, player->reach);
            target.q = vu0_add_xyz(target.q, player->position);
            camera_place_at_heading(player->camera, &target, player->angle[2], 0.0f);
        }
    }
}
