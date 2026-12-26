#include "common.h"
#include "names/level_05.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0xAC];
    u8 *vars;
    u8 padB0[0xBC - 0xB0];
    s16 class_id;
    u8 padBE[0x100 - 0xBE];
} Moby;
typedef struct {
    s32 turret_indices[4];
    s32 f10[4];
    s32 area_indices[4];
} TurretAreaRows;
extern void moby_set_state_level(u8 *object, s32 new_state, s32 param);
extern s32 turret_area_is_clear(Moby *);
extern Moby *moby_array_short;
extern s32 game_frame_count;

/* For state 0, clear the flag of each linked row and hand the object to state 1; for state 1, mark the matching rows. */
void turret_area_watcher_update_l05(u8 *arg0) {
    TurretAreaRows *rows;
    u8 *o;
    s32 i;

    rows = *(TurretAreaRows **)(arg0 + 0xAC);
    switch (arg0[0x20]) {
    case 0:
        arg0[0x30] = 0xFF;
        if (game_frame_count < 0xF) {
            return;
        }
        for (i = 0; i < 4; i++) {
            if (rows->turret_indices[i] != -1 && rows->f10[i] != -1 && rows->area_indices[i] != -1) {
                if (moby_array_short[rows->turret_indices[i]].class_id == 0x2075) {
                    o = moby_array_short[rows->turret_indices[i]].vars;
                    if (o != NULL) {
                        o = *(u8 **)(o + 0xC);
                        if (o != NULL) {
                            o = *(u8 **)(o + 0xAC);
                            if (o != NULL) {
                                *(u16 *)(o + 0x58) = 0;
                            }
                        }
                    }
                }
            }
        }
        moby_set_state_level(arg0, 1, -1);
        return;
    case 1:
        for (i = 0; i < 4; i++) {
            if (rows->turret_indices[i] != -1 && rows->f10[i] != -1 && rows->area_indices[i] != -1
                && moby_array_short[rows->turret_indices[i]].class_id == 0x2075 && turret_area_is_clear(&moby_array_short[rows->area_indices[i]]) != 0) {
                o = moby_array_short[rows->turret_indices[i]].vars;
                if (o != NULL) {
                    o = *(u8 **)(o + 0xC);
                    if (o != NULL) {
                        o = *(u8 **)(o + 0xAC);
                        if (o != NULL) {
                            *(u16 *)(o + 0x58) = 10;
                        }
                    }
                }
            }
        }
        break;
    }
}
