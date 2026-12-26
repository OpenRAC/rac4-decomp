/* C adapted from OpenRAC/rac3-decomp mp_init_controllers. */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/game.h"
#include "names/pal/resident_data.h"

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
extern PadState *D_0021DE5C;
extern PadState *second_player_pad;
extern void mtap_init(void);
extern s32 pad_init(s32);
extern s32 mtap_port_open(s32);
extern s32 mtap_get_connection(s32);
extern s32 pad_port_open(s32, s32, void *);
extern void pad_reset_input(PadState *);
extern s32 level_is_current_21_to_35(void);

/* Opens both controller ports and their four slots, then picks the default pads. */
void input_pads_init(void) {
    s32 taps[2];
    s32 i;
    s32 port;
    s32 slot;
    PadState *pad;

    mtap_init();
    pad_init(0);
    mtap_port_open(0);
    taps[0] = mtap_get_connection(0);
    mtap_port_open(1);
    taps[1] = mtap_get_connection(1);
    for (i = 0; i < 8; i++) {
        pad = &main_pad[i];
        port = i >= 4;
        slot = i % 4;
        pad_reset_input(pad);
        pad_port_open(port, slot, pad);
        pad->slot = slot;
        pad->port = port;
        pad->f198 = 0;
        pad->multitap = taps[port];
        pad->f56C = 0;
        pad->f570 = 0;
    }
    first_player_pad = main_pad;
    if (level_is_current_21_to_35() != 0) {
        D_0021DE5C = second_player_pad = &main_pad[1];
    } else {
        D_0021DE5C = second_player_pad = &main_pad[4];
    }
}
