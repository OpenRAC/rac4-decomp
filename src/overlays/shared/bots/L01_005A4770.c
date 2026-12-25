#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"

extern u8 *func_005A3780(const u8 *);
extern void *func_L00_005F2FB8(void);
extern s32 game_frame_count[1];

typedef struct {
    s32 f0;
    const u8 *f4;
    s32 f8;
    s32 fC;
    s32 f10;
    s32 f14;
} SquadCommand;

typedef struct {
    u8 pad0[9];
    u8 f9;
    u8 padA[2];
    s32 fC;
    u8 pad10[16];
} SquadCommandType;

extern SquadCommand squad_commands[];
extern SquadCommandType squad_command_types[];

static __inline__ void clear_slot(SquadCommand *p) {
    p->f4 = 0;
    p->f0 = 0;
    p->f8 = -1;
    p->f10 = 0;
    p->fC = 0;
    p->f14 = -1;
}

/* Queues a squad command for a target: expired entries are cleared, then a free entry is taken,
   or else the oldest. A unique command already queued for the same target is not added again,
   and nothing happens unless the squad flags allow commands. */
void func_L01_005A4770(s32 command, const u8 *target, s32 param) {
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
        s32 duration = squad_command_types[squad_commands[i].f0].fC;

        if ((squad_commands[i].f10 == 0 && duration > 0 && game_frame_count[0] - squad_commands[i].fC >= duration) ||
            game_frame_count[0] < squad_commands[i].fC) {
            clear_slot(&squad_commands[i]);
        }
        if (squad_commands[i].f0 == 0) {
            slot = &squad_commands[i];
        } else {
            if (squad_commands[i].f0 == command && squad_command_types[command].f9 != 0 && squad_commands[i].f4 == target) {
                return;
            }
            if (slot == 0) {
                slot = &squad_commands[i];
            } else if (slot->f0 != 0) {
                if (squad_commands[i].fC < slot->fC) {
                    slot = &squad_commands[i];
                }
            }
        }
    }

    record = func_005A3780(target);
    slot->f0 = command;
    slot->f8 = param;
    slot->f4 = target;
    slot->fC = game_frame_count[0];
    slot->f10 = 0;
    cuboid_index = -1;
    if (record != 0) {
        cuboid_index = *(s32 *)(record + 0xC);
    }
    slot->f14 = cuboid_index;
}
