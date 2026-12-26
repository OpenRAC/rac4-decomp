#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_L00_00702ED0(void);
extern void func_L00_00703588(void);
extern void net_receive_shot(void);
extern void net_receive_vehicle_state(void);
extern void func_L00_00703488(void);
extern void net_receive_match_scores(void);
extern void net_receive_hero_state(void);
extern void func_L00_00703218(void);
extern void func_L00_007032A8(void);
extern void net_receive_hero_sound_event(void);
extern void func_00703748(void);
extern void net_receive_hero_delta(void);
extern void func_L00_00703540(void);
extern void func_00703768(void);
extern u32 net_message_zero_game_handler_short[];

// Install the message handlers into the `net_message_zero_game_handler_short` table (the variant whose slots
// are filled by local functions).
void net_install_game_handlers(void) {
    net_message_zero_game_handler_short[0] = (u32)&func_L00_00702ED0;
    net_message_zero_game_handler_short[1] = (u32)&net_receive_shot;
    net_message_zero_game_handler_short[3] = (u32)&net_receive_vehicle_state;
    net_message_zero_game_handler_short[4] = (u32)&func_L00_00703488;
    net_message_zero_game_handler_short[5] = (u32)&net_receive_match_scores;
    net_message_zero_game_handler_short[9] = (u32)&net_receive_hero_state;
    net_message_zero_game_handler_short[10] = (u32)&func_L00_00703218;
    net_message_zero_game_handler_short[11] = (u32)&func_L00_007032A8;
    net_message_zero_game_handler_short[14] = (u32)&net_receive_hero_sound_event;
    net_message_zero_game_handler_short[12] = (u32)&func_00703748;
    net_message_zero_game_handler_short[15] = (u32)&net_receive_hero_delta;
    net_message_zero_game_handler_short[16] = (u32)&func_L00_00703540;
    net_message_zero_game_handler_short[17] = (u32)&func_L00_00703588;
    net_message_zero_game_handler_short[18] = (u32)&func_00703768;
}
