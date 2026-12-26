/* cflags: @divpad -mvu0-use-vf0-vf3 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u16 count;
    u16 f2;
    u32 best;
    u32 flags;
} StatRecord;

typedef struct {
    u8 pad0[0x10];
    vu0_q pos;
    u8 state;
    u8 pad21[0xF];
    union {
        u64 mode;
        u8 bytes[8];
    } f30;
} Moby;

typedef struct {
    u8 pad0[0x1A0];
    s32 buttons;
} Pad;

typedef struct {
    u8 pad0[0xA0];
    vu0_q pos;
    u8 padB0[0x5F0 - 0xB0];
    Moby *target;
    u8 pad5F4[0x25CC - 0x5F4];
    s32 state;
    u8 pad25D0[0x2F00 - 0x25D0];
    Pad *pad;
} Hero;

extern s32 current_level;
extern StatRecord player_action_records[];
extern u32 play_time_frames;

static __inline__ f32 distance_between(vu0_q from, const vu0_q *to) {
    vu0_q saved[2];
    vu0_q offset = vu0_sub_xyz(from, *to);
    vu0_q root = vu0_sqrt(vu0_dot_xyz(offset, offset), saved);
    return vu0_read_x(root);
}

/* Drops the hero's target when it is too far or no longer valid, recording the loss of an invalid one. */
void hero_update_target(Hero *hero) {
    f32 distance;
    Moby *target;
    StatRecord *record;

    if (hero->state == 0x31) {
        hero->target = 0;
    } else if (hero->target != 0) {
        distance = distance_between(hero->pos, &hero->target->pos);
        if (30.0f < distance) {
            hero->target = 0;
        }
        if ((hero->pad->buttons & 3) != 3) {
            hero->target = 0;
        }
        target = hero->target;
        if (target != 0) {
            if ((target->f30.mode & (((u64)0x8010) << 29)) != (((u64)0x8000) << 29) || target->state == 0xFE ||
                target->state == 0xFD || target->f30.bytes[1] == 0) {
                StatRecord *records = player_action_records;
                hero->target = 0;
                record = &records[10];
                if (records[10].count < 0xFFFF) {
                    records[10].count++;
                }
                if (play_time_frames > record->best) {
                    record->best = play_time_frames;
                }
                record->flags = record->flags | (1 << ((current_level - 1) % 20)) | 0x80000000;
            }
        }
    }
}
