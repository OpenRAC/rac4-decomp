#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"
#include "names/pal/resident_data.h"

typedef struct Slot {
    s32 kind;
    u8 *owner;
    s32 f8;
    s32 start;
    s32 held;
    s32 f14;
} Slot;
typedef struct Info {
    s32 f0;
    s32 f4;
    u8 f8;
    u8 shared;
    u8 fA[2];
    s32 duration;
    u8 f10[0x10];
} Info;

extern Slot D_003B7F30[8];
extern Info D_003B7D90[];
extern s32 game_frame_count[1];
extern s32 squad_get(void);
extern u8 *moby_get_interact_record(const u8 *object);

/* Queues a squad command for a target: expired entries are cleared, then a free entry is taken,
   or else the oldest. A unique command already queued for the same target is not added again,
   and nothing happens unless the squad flags allow commands. */
void squad_command_add(s32 kind, u8 *owner, s32 param)
{
    u8 *state;
    Slot *found;
    s32 i;
    u8 *info;

    state = (u8 *)squad_get();
    if (state[1] != 0 || state[0] == 0 || state[3] == 0)
        return;
    found = 0;
    for (i = 0; i < 8; i++) {
        Slot *slot = &D_003B7F30[i];
        s32 duration = D_003B7D90[D_003B7F30[i].kind].duration;
        if ((D_003B7F30[i].held == 0 && duration > 0 && game_frame_count[0] - D_003B7F30[i].start >= duration) || game_frame_count[0] < D_003B7F30[i].start) {
            slot->owner = 0;
            slot->kind = 0;
            slot->f8 = -1;
            slot->held = 0;
            slot->start = 0;
            slot->f14 = -1;
        }
        if (D_003B7F30[i].kind == 0) {
            found = &D_003B7F30[i];
        } else {
            if (D_003B7F30[i].kind == kind && D_003B7D90[kind].shared && D_003B7F30[i].owner == owner)
                return;
            if (found == 0)
                found = &D_003B7F30[i];
            else if (found->kind != 0 && D_003B7F30[i].start < found->start)
                found = &D_003B7F30[i];
        }
    }
    info = moby_get_interact_record(owner);
    found->kind = kind;
    found->f8 = param;
    found->owner = owner;
    found->start = game_frame_count[0];
    found->held = 0;
    found->f14 = info ? *(s32 *)(info + 0xC) : -1;
}
