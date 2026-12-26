#include "common.h"
#include "names/levels.h"
#include "names/resident_data.h"

extern void func_00703770(void);
extern void func_00703778(void);
extern void func_00703780(void);
extern void func_00703788(void);
extern void func_00703790(void);
extern void func_00703798(void);
extern void func_007037A0(void);
extern void func_007037A8(void);
extern void func_007037B0(void);
extern void func_007037B8(void);
extern s32 net_skip_vehicle_state(s32, s32, s32, u8 *);
extern s32 net_skip_hero_state(s32, s32, s32, s32);
extern void net_skip_guber_event(void);
extern u32 net_message_zero_game_handler_short[];

// Install the handlers into the `net_message_zero_game_handler_short` table (the variant whose slots mostly
// point at the resident stubs 0x703770-0x7037B8).
void net_install_skip_handlers(void) {
    net_message_zero_game_handler_short[0] = (u32)&func_00703770;
    net_message_zero_game_handler_short[1] = (u32)&func_00703770;
    net_message_zero_game_handler_short[2] = (u32)&func_00703778;
    net_message_zero_game_handler_short[3] = (u32)&net_skip_vehicle_state;
    net_message_zero_game_handler_short[4] = (u32)&func_00703780;
    net_message_zero_game_handler_short[5] = (u32)&func_00703788;
    net_message_zero_game_handler_short[9] = (u32)&net_skip_hero_state;
    net_message_zero_game_handler_short[10] = (u32)&func_00703790;
    net_message_zero_game_handler_short[11] = (u32)&func_00703798;
    net_message_zero_game_handler_short[14] = (u32)&func_007037A0;
    net_message_zero_game_handler_short[12] = (u32)&net_skip_guber_event;
    net_message_zero_game_handler_short[15] = (u32)&func_007037A8;
    net_message_zero_game_handler_short[16] = (u32)&func_007037B0;
    net_message_zero_game_handler_short[17] = (u32)&func_007037B0;
    net_message_zero_game_handler_short[18] = (u32)&func_007037B8;
}
