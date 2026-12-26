#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 *func_005A3780(const u8 *);
extern void *func_L00_005F2FB8(void);
extern s32 game_frame_count[1];

typedef struct {
    s32 type;
    const u8 *target;
    s32 param;
    s32 start_frame;
    s32 claimer;
    s32 cuboid_index;
} SquadCommand;

typedef struct {
    u8 pad0[9];
    u8 is_unique;
    u8 padA[2];
    s32 duration;
    u8 pad10[16];
} SquadCommandType;

extern SquadCommand squad_commands[];
extern SquadCommandType squad_command_types[];

static __inline__ void clear_slot(SquadCommand *p) {
    p->target = 0;
    p->type = 0;
    p->param = -1;
    p->claimer = 0;
    p->start_frame = 0;
    p->cuboid_index = -1;
}

/* Queues a squad command for a target: expired entries are cleared, then a free entry is taken,
   or else the oldest. A unique command already queued for the same target is not added again,
   and nothing happens unless the squad flags allow commands. */
void squad_command_add(s32 command, const u8 *target, s32 param) {
    u8 *squad_flags = func_L00_005F2FB8();
    s32 i;
    SquadCommand *slot;
    u8 *record;
    s32 cuboid_index;

    if (squad_flags[1] != 0) return;
    if (squad_flags[0] == 0) return;
    if (squad_flags[3] == 0) return;

    slot = 0;
    for (i = 0; i < 8; i++) {
        s32 duration = squad_command_types[squad_commands[i].type].duration;

        if ((squad_commands[i].claimer == 0 && duration > 0 && game_frame_count[0] - squad_commands[i].start_frame >= duration) ||
            game_frame_count[0] < squad_commands[i].start_frame) {
            clear_slot(&squad_commands[i]);
        }
        if (squad_commands[i].type == 0) {
            slot = &squad_commands[i];
        } else {
            if (squad_commands[i].type == command && squad_command_types[command].is_unique != 0 && squad_commands[i].target == target) {
                return;
            }
            if (slot == 0) {
                slot = &squad_commands[i];
            } else if (slot->type != 0) {
                if (squad_commands[i].start_frame < slot->start_frame) {
                    slot = &squad_commands[i];
                }
            }
        }
    }

    record = func_005A3780(target);
    slot->type = command;
    slot->param = param;
    slot->target = target;
    slot->start_frame = game_frame_count[0];
    slot->claimer = 0;
    cuboid_index = -1;
    if (record != 0) {
        cuboid_index = *(s32 *)(record + 0xC);
    }
    slot->cuboid_index = cuboid_index;
}
