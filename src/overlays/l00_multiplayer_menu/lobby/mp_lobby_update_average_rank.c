#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern u8 local_is_host[];
typedef struct {
    u8 pad0[0x104];
    u8 ids[10];
    u8 pad10E[0x124 - 0x10E];
    f32 vals[10];
} Board;
extern Board *match_setup;
extern u8 D_001725F0[];
extern s32 func_0070C410(s32);
extern void func_0070CB48(void *, s32, void *);
extern s32 mp_game_settings_construct(void *);
extern void mp_game_settings_destructor(void *, s32);
extern void mp_game_setting_value_set(void *, s32, s32);
extern s32 mp_skill_level(f32);

/* On the host, averages the rank level of the players in the lobby and writes it into game
   setting 4, then publishes the settings. */
void mp_lobby_update_average_rank(void) {
    u8 settings[0x470];
    s32 total_level;
    s32 player_count;
    s32 i;
    s32 average_level;

    if (local_is_host[0] != 0 && match_setup != NULL) {
        total_level = 0;
        player_count = 0;
        for (i = 0; i < 10; i++) {
            if (match_setup->ids[i] != 0xFF) {
                player_count++;
                total_level += mp_skill_level(match_setup->vals[i]);
            }
        }
        if (player_count > 0) {
            average_level = (f32)total_level / (f32)player_count;
            mp_game_settings_construct(settings);
            mp_game_setting_value_set(settings, func_0070C410(4), average_level);
            func_0070CB48(settings, 4, D_001725F0);
            mp_game_settings_destructor(settings, 2);
        }
    }
}
