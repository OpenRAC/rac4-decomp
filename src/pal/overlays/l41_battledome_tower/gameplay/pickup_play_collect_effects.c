/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_41.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct {
    u8 pad0[0x10];
    vu0_q position;
    u8 pad20[0x34 - 0x20];
    u16 flags;
    u8 pad36[0x67 - 0x36];
    u8 hidden;
    u8 pad68[0x98 - 0x68];
    s32 shown;
    u8 pad9C[0xBC - 0x9C];
    s16 type;
} Moby;

typedef unsigned int u128 __attribute__((mode(TI)));

typedef struct {
    s32 value;
} Counter;

typedef struct {
    vu0_q vector;
} Direction;

s32 pickup_debris_last_frame = 0;
Counter pickup_recent_debris_amount = {0};
extern s32 game_frame_count;
extern s32 active_pickup_count_l41;
extern s32 pickup_collect_sound_frame;
extern s32 D_0022370C;
extern s32 sound_play_moby_pal(s32, s32, void *);
extern s32 sound_set_offset_pal(s16, const vu0_q *);
extern void *particle_spawn_jittered_puff(vu0_q *, s32, f32, f32, f32, f32, f32, s32);
extern void int_move_toward(void *, s32, s32);
extern void moby_break_into_pieces(Moby *, s32, u128, f32, f32, f32, f32, s32, f32, f32, s32, s32, s32, s32, f32, f32, s32, s32, s32, s32);
extern void func_00474368(void *, s32, s32);

/* Plays a pickup's collect effects: a sound and rings, and debris pieces that thin out when many pickups were taken recently; then hides it. */
void pickup_play_collect_effects(Moby *moby, s32 unused, Moby *source) {
    vu0_q offset;
    vu0_q position;
    Direction direction;
    s32 i;
    s32 amount;
    s32 debris;
    s32 elapsed;
    s32 sound;
    void *ring;

    if (abs_asm(game_frame_count - pickup_collect_sound_frame) >= 2) {
        sound = sound_play_moby_pal(0, 0, moby);
        offset = vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F000000));
        sound_set_offset_pal(sound, &offset);
        pickup_collect_sound_frame = game_frame_count;
    }
    if (abs_asm(game_frame_count - D_0022370C) >= 2) {
        D_0022370C = game_frame_count;
    }
    position = moby->position;
    position = vu0_add_z(position, vu0_scalar(0x3E99999A));
    i = 4;
    ring = particle_spawn_jittered_puff(&position, 1, 0.3f, 1.01f, 1.075f, 0.05f, 50000.0f, 0x40808080);
    /* FAKEMATCH: this empty asm keeps the counter in $s0 and makes no code. It ties the counter to the first call's result, so an
     * insn still stands behind the call in sched2. Without it the call ends its block, all insns become its dependents, and the
     * first half of the colour (`lui $a2, 0x4080`) goes in front of the 0.3f in $f12; the disc has it behind. */
    __asm__("" : "=r"(i) : "0"(i), "r"(ring));
    do {
        particle_spawn_jittered_puff(&position, 1, 0.3f, 1.01f, 1.07f, 0.05f, 50000.0f, 0x40808080);
    } while (--i >= 0);
    /* FAKEMATCH: nothing reads the direction, and it makes no code: a struct assignment is removed only behind the register
     * allocation. The disc saves $s3 and keeps source in it over the calls (0x413164, 0x413188) without ever reading it. */
    if (source != 0) {
        direction = (Direction){source->position};
    } else {
        direction = (Direction){vu0_pack(vu0_xy_zero(), vu0_zw_const(0x3F800000))};
    }
    elapsed = abs_asm(game_frame_count - pickup_debris_last_frame);
    if (elapsed >= 0xc9) {
        pickup_debris_last_frame = game_frame_count;
        pickup_recent_debris_amount.value = 0;
    } else if (game_frame_count != pickup_debris_last_frame) {
        int_move_toward(&pickup_recent_debris_amount.value, 0, elapsed >> 2);
        pickup_debris_last_frame = game_frame_count;
    }
    if (active_pickup_count_l41 >= 0xFB && pickup_recent_debris_amount.value < 5) {
        amount = 4;
    } else if (active_pickup_count_l41 >= 0xC9 && pickup_recent_debris_amount.value < 10) {
        amount = 3;
    } else if (active_pickup_count_l41 >= 0x97 && pickup_recent_debris_amount.value < 15) {
        amount = 2;
    } else if (active_pickup_count_l41 < 0x65) {
        amount = 0;
    } else {
        amount = pickup_recent_debris_amount.value < 20;
    }
    if (amount != 0) {
        debris = 0;
        pickup_recent_debris_amount.value = pickup_recent_debris_amount.value + amount;
        switch (moby->type) {
        case 0x1FF:
        case 0x1ABA:
        case 0x1ABB:
        case 0x1ABC:
        case 0x1ABD:
        case 0x1ABE:
        case 0x1ABF:
        case 0x1AC0:
        case 0x1AC1:
        case 0x1AF2:
        case 0x1B09:
        case 0x1B0A:
        case 0x1B0B:
        case 0x1B4B:
            switch (amount) {
            case 1:
                debris = 1;
                break;
            case 2:
                debris = 5;
                break;
            case 3:
            default:
                debris = 0x25;
                break;
            }
            break;
        case 0x1F5:
        case 0x200:
            debris = (1 << (amount - 1)) - 1;
            if (!(debris < 0x10)) {
                debris = 0xF;
            }
            break;
        }
        if (debris != 0) {
            moby_break_into_pieces(moby, debris, 0, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3, 0, 0);
        }
    }
    moby->flags |= 1;
    func_00474368(moby, 3, -1);
    moby->shown = 0;
    moby->hidden = 0xc;
}
