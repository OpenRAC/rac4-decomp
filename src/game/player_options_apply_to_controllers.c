/* cflags: -mvu0-use-vf0-vf10 */
#include "common.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    char _p0[0x10];
    s32 f10;
    s32 local_players;
} OnlineSessionState;

typedef struct {
    char _p0[0x104];
    u8 f104[10];
} MatchSetup;

extern OnlineSessionState online_session_state;
extern MatchSetup *match_setup;
typedef struct {
    s32 r0[4];
    s32 r1[4];
    s32 r2[4];
    s32 r3[4];
    s32 r4[4];
    s32 r5[4];
    s32 r6[4];
    s32 r7[4];
    s32 r8[4];
    s32 f90[3];
    u8 f9C[8];
} Saved;

typedef struct {
    s32 r0[8];
    s32 r1[8];
    s32 r2[8];
    s32 r3[8];
    s32 r4[8];
    s32 r5[8];
    s32 r6[8];
    s32 r7[8];
    s32 r8[8];
    u8 controller_layout[8];
    u8 f128[8];
    s32 controller_index[4];
} PlayerOptionSlots;

extern Saved player_control_options;
extern PlayerOptionSlots player_option_slots;
extern u8 control_layout[][4];

/* Copies each local player's saved settings into the slot of its controller, with the byte that belongs to the player's place in the game. */
void player_options_apply_to_controllers(void) {
    s32 i;
    s32 j;
    s32 n;
    s32 slot;
    s32 k;
    s32 count = online_session_state.local_players;

    for (i = 0; i < count; i++) {
        n = -1;
        for (j = 0; j < 10; j++) {
            if (match_setup->f104[j] == online_session_state.f10) {
                n++;
                if (n == i) {
                    slot = j;
                    break;
                }
            }
        }
        k = player_option_slots.controller_index[i];
        if (k != -1) {
            player_option_slots.r0[k] = player_control_options.r0[i];
            player_option_slots.r1[k] = player_control_options.r1[i];
            player_option_slots.r2[k] = player_control_options.r2[i];
            player_option_slots.r3[k] = player_control_options.r3[i];
            player_option_slots.r4[k] = player_control_options.r4[i];
            player_option_slots.r5[k] = player_control_options.r5[i];
            player_option_slots.r6[k] = player_control_options.r6[i];
            player_option_slots.r7[k] = player_control_options.r7[i];
            player_option_slots.r8[k] = player_control_options.r8[i];
            player_option_slots.controller_layout[k] = control_layout[slot][0];
            player_option_slots.f128[k] = player_control_options.f9C[k];
        }
    }
}
