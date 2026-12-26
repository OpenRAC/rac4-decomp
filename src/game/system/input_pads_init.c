#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x198];
    s32 f198;
    u8 pad19C[0x54C - 0x19C];
    u8 port;
    u8 pad54D[3];
    u8 multitap;
    u8 pad551[7];
    u8 slot;
    u8 pad559[0x56C - 0x559];
    s32 f56C;
    s32 f570;
    u8 pad574[0x5C0 - 0x574];
} PadState;

extern PadState main_pad[];
extern PadState *first_player_pad;
extern PadState *second_player_pad;
extern PadState *D_0021DDD4;
extern int mtap_init(void);
extern s32 pad_init(s32);
extern s32 mtap_port_open(s32);
extern s32 mtap_get_connection(s32);
extern s32 pad_port_open(s32, s32, PadState *);
extern void pad_reset_input(PadState *);
extern s32 level_is_current_21_to_35(void);

/* Initializes controller input: opens the multitap ports and all eight pad ports and clears
   their state. */
void input_pads_init(void)
{
    s32 i;
    s32 port;
    s32 slot;
    s32 multitap_state[2];

    mtap_init();
    pad_init(0);
    mtap_port_open(0);
    multitap_state[0] = mtap_get_connection(0);
    mtap_port_open(1);
    multitap_state[1] = mtap_get_connection(1);
    i = 0;
    do {
        port = i > 3;
        slot = i % 4;
        pad_reset_input(&main_pad[i]);
        pad_port_open(port, slot, &main_pad[i]);
        main_pad[i].slot = slot;
        main_pad[i].port = port;
        main_pad[i].f198 = 0;
        main_pad[i].multitap = multitap_state[port];
        main_pad[i].f56C = 0;
        main_pad[i].f570 = 0;
        i++;
    } while (i < 8);
    first_player_pad = main_pad;
    if (level_is_current_21_to_35()) {
        D_0021DDD4 = second_player_pad = main_pad + 1;
    } else {
        D_0021DDD4 = second_player_pad = main_pad + 4;
    }
}
