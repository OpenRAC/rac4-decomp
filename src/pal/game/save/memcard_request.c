#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
#include "names/pal/resident_data.h"

typedef struct MemcardState {
    u8 pad0[0x10];
    s32 card_status;
    u8 pad14[0x19C];
    s32 x1B0;
} MemcardState;

extern MemcardState memcard_state_pal;
extern s32 memcard_request_flags;
extern u8 D_002214E0__pal;
extern u8 D_002214E8__pal;
s32 D_0021F1D8 = 0;
s32 memcard_write_done_callback = 0;
s32 D_0021F1E0 = 0;
s32 D_0021F1E4 = 0;
s32 D_0021F1E8 = 0;
s32 D_0021F1EC = 0;

extern void memcard_screen_clear_reply(void);
extern s32 memcard_request_save_slot(s32 a);

/* Posts a memory card request. Kinds 1 and 2 take slot `slot` and two callbacks (2 probably
   without asking first), 3 takes a slot, a value and a callback, 4 records a slot from 0 to 4
   and a callback, and 5 to 7 only set a request bit. Returns nonzero only for an accepted kind
   4. */
s32 memcard_request(s32 kind, s32 slot, s32 arg_b, s32 arg_c) {
    s32 r;
    s32 f;
    s32 m1;
    s32 m2;
    s32 m3;

    r = 0;
    switch (kind) {
    case 1:
    case 2:
        D_0021F1EC = slot;
        D_0021F1D8 = arg_b;
        memcard_write_done_callback = arg_c;
        memcard_state_pal.x1B0 = 0;
        D_0021F1E0 = 0;
        D_0021F1E4 = 0;
        D_0021F1E8 = 0;
        D_002214E8__pal = 0;
        D_002214E0__pal = 0;
        memcard_screen_clear_reply();
        memcard_state_pal.card_status = 0;
        memcard_request_flags &= ~4;
        memcard_request_flags |= 2;
        memcard_request_flags &= ~0x10;
        memcard_request_flags &= ~0x4000;
        if (kind == 2) {
            memcard_request_flags |= 0x4000;
        }
        break;
    case 3:
        D_0021F1E4 = arg_c;
        memcard_state_pal.x1B0 = 0;
        memcard_state_pal.card_status = 0;
        D_0021F1E0 = arg_b;
        D_0021F1EC = slot;
        D_0021F1D8 = 0;
        memcard_write_done_callback = 0;
        D_0021F1E8 = 0;
        D_002214E8__pal = 0;
        memcard_screen_clear_reply();
        D_002214E0__pal = 1;
        memcard_request_flags |= 4;
        memcard_request_flags &= ~2;
        memcard_request_flags &= ~0x10;
        memcard_request_flags &= ~0x4000;
        break;
    case 4:
        r = memcard_request_save_slot(slot);
        if (r != 0) {
            D_0021F1E8 = arg_c;
            memcard_request_flags |= 0x10;
            memcard_request_flags &= ~4;
            memcard_request_flags &= ~2;
            memcard_state_pal.x1B0 = 0;
            memcard_state_pal.card_status = 0;
            D_0021F1D8 = 0;
            memcard_write_done_callback = 0;
            D_0021F1E0 = 0;
            D_0021F1E4 = 0;
            D_002214E8__pal = 0;
            D_002214E0__pal = 0;
            memcard_screen_clear_reply();
        }
        break;
    case 6:
        memcard_state_pal.x1B0 = 0;
        memcard_request_flags |= 0x800;
        break;
    case 5:
        memcard_request_flags |= 8;
        break;
    case 7:
        memcard_request_flags |= 0x200;
        break;
    }
    return r;
}
