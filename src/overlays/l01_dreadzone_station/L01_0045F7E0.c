/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_01.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x1C];
    s32 f1C;
    s32 f20;
    s32 f24;
} Group;

typedef struct Moby {
    vu0_q f0;
    vu0_q f10;
    u8 f20;
    u8 pad21[0xF];
    u8 f30;
    u8 f31;
    u8 pad32[2];
    u16 f34;
    u8 pad36[0x62];
    s32 f98;
    u8 pad9C[0x10];
    Group *fAC;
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
extern s32 D_00222D60;
extern u16 *moby_group_lists[];
extern void moby_set_state(Moby *, s32, s32);

/* Starts a linked group: hides its state, lifts every member of its moby list to a fixed height,
   then places the group's leading moby and resets the hero's counters. */
s32 func_L01_0045F7E0(Moby *self) {
    Group *group;
    u16 *member;
    Moby *lead;

    if (self->f20 != 0) {
        return 0;
    }
    self->f30 = 0xFF;
    group = self->fAC;
    group->f24 = 0;
    member = moby_group_lists[group->f1C];
    while ((group->f1C & 0xFF) != 0xFF && group->f1C <= D_00222D60 && member != 0
           && ((s16)member[-1] >= 0 || member == moby_group_lists[group->f1C])) {
        Moby *rider = moby_array + (*member & 0x7FFF);
        if (rider == 0) {
            break;
        }
        rider->f10 = vu0_set_z(rider->f10, vu0_const_x(0x43488000));
        member++;
    }
    lead = moby_array + group->f20;
    lead->f10 = vu0_set_z(lead->f10, vu0_const_x(0x4346B9DB));
    lead->f98 = 0;
    lead->f31 = 0;
    lead->f34 |= 3;
    message_records.f48D8 = 0;
    message_records.f59C4 = 0;
    message_records.f4D64 = 0;
    moby_set_state(self, 1, 0);
    return 1;
}
