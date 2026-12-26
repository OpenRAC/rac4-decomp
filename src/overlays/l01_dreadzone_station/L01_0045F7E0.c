/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    s32 group_index;
    s32 leader_index;
    s32 f24;
} LinkedGroupMissionVars;

typedef struct Moby {
    vu0_q bounding_sphere;
    vu0_q position;
    u8 state;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 mode_flags;
    u8 pad36[0x62];
    s32 collision;
    u8 pad9C[0x10];
    LinkedGroupMissionVars *pvars;
    u8 padB0[0x50];
} Moby;

typedef struct {
    u8 pad0[0x48D8];
    s16 f48D8;
    u8 pad48DA[0x4D64 - 0x48DA];
    s16 f4D64;
    u8 pad4D66[0x59C4 - 0x4D66];
    s16 f59C4;
} Hero;

extern Hero message_records;
extern Moby *moby_array;
extern s32 moby_group_last_index;
extern u16 *moby_group_lists[];
extern void moby_set_state(Moby *, s32, s32);

/* Starts a linked group: hides its state, lifts every member of its moby list to a fixed height,
   then places the group's leading moby and resets the hero's counters. */
s32 func_L01_0045F7E0(Moby *self) {
    LinkedGroupMissionVars *group;
    u16 *member;
    Moby *lead;

    if (self->state != 0) {
        return 0;
    }
    self->f30 = 0xFF;
    group = self->pvars;
    group->f24 = 0;
    member = moby_group_lists[group->group_index];
    while ((group->group_index & 0xFF) != 0xFF && group->group_index <= moby_group_last_index && member != 0
           && ((s16)member[-1] >= 0 || member == moby_group_lists[group->group_index])) {
        Moby *rider = moby_array + (*member & 0x7FFF);
        if (rider == 0) {
            break;
        }
        rider->position = vu0_set_z(rider->position, vu0_const_x(0x43488000));
        member++;
    }
    lead = moby_array + group->leader_index;
    lead->position = vu0_set_z(lead->position, vu0_const_x(0x4346B9DB));
    lead->collision = 0;
    lead->f31 = 0;
    lead->mode_flags |= 3;
    message_records.f48D8 = 0;
    message_records.f59C4 = 0;
    message_records.f4D64 = 0;
    moby_set_state(self, 1, 0);
    return 1;
}
