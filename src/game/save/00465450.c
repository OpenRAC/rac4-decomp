/* cflags: */
/* C from the PAL source src/pal/game/save/00466458.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct State {
    u8 pad0[0x10];
    s32 card_status;
    u8 pad14[0x19C];
    s32 x1B0;
} State;

extern State memcard_state;
extern s32 memcard_request_flags;
extern u8 D_002213E0;
extern u8 D_002213E8;
s32 D_0021F158 = 0;
s32 D_0021F15C = 0;
s32 D_0021F160 = 0;
s32 D_0021F164 = 0;
s32 D_0021F168 = 0;
s32 D_0021F16C = 0;

extern void func_00465F18(void);
extern s32 func_00465AB0(s32 a);

/* Posts a memory card request. Kinds 1 and 2 take slot `slot` and two callbacks (2 probably
   without asking first), 3 takes a slot, a value and a callback, 4 records a slot from 0 to 4
   and a callback, and 5 to 7 only set a request bit. Returns nonzero only for an accepted kind
   4. */
s32 func_00465C10(s32 kind, s32 slot, s32 arg_b, s32 arg_c) {
    s32 accepted;
    s32 f;
    s32 m1;
    s32 m2;
    s32 m3;

    accepted = 0;
    switch (kind) {
    case 1:
    case 2:
        D_0021F16C = slot;
        D_0021F158 = arg_b;
        D_0021F15C = arg_c;
        memcard_state.x1B0 = 0;
        D_0021F160 = 0;
        D_0021F164 = 0;
        D_0021F168 = 0;
        D_002213E8 = 0;
        D_002213E0 = 0;
        func_00465F18();
        memcard_state.card_status = 0;
        memcard_request_flags &= ~4;
        memcard_request_flags |= 2;
        memcard_request_flags &= ~0x10;
        memcard_request_flags &= ~0x4000;
        if (kind == 2) {
            memcard_request_flags |= 0x4000;
        }
        break;
    case 3:
        D_0021F164 = arg_c;
        memcard_state.x1B0 = 0;
        memcard_state.card_status = 0;
        D_0021F160 = arg_b;
        D_0021F16C = slot;
        D_0021F158 = 0;
        D_0021F15C = 0;
        D_0021F168 = 0;
        D_002213E8 = 0;
        func_00465F18();
        D_002213E0 = 1;
        memcard_request_flags |= 4;
        memcard_request_flags &= ~2;
        memcard_request_flags &= ~0x10;
        memcard_request_flags &= ~0x4000;
        break;
    case 4:
        accepted = func_00465AB0(slot);
        if (accepted != 0) {
            D_0021F168 = arg_c;
            memcard_request_flags |= 0x10;
            memcard_request_flags &= ~4;
            memcard_request_flags &= ~2;
            memcard_state.x1B0 = 0;
            memcard_state.card_status = 0;
            D_0021F158 = 0;
            D_0021F15C = 0;
            D_0021F160 = 0;
            D_0021F164 = 0;
            D_002213E8 = 0;
            D_002213E0 = 0;
            func_00465F18();
        }
        break;
    case 6:
        memcard_state.x1B0 = 0;
        memcard_request_flags |= 0x800;
        break;
    case 5:
        memcard_request_flags |= 8;
        break;
    case 7:
        memcard_request_flags |= 0x200;
        break;
    }
    return accepted;
}



typedef struct {
    u8 pad0[0x14];
    s32 level;
    u8 pad18[0x20 - 0x18];
} SaveMenuEntry;

typedef struct {
    u8 pad0[0x18];
    s16 save_slot;
    u8 pad1A[0x20 - 0x1A];
    SaveMenuEntry e[13];
    u8 pad1C0[0x1C4 - 0x1C0];
    s32 job_state;
    u8 pad1C8[4];
    s32 queued_job;
} SaveSelectionState;


extern s32 is_online_game;
extern s32 memcard_screen_reply;
extern s32 memcard_request_flags;



void memcard_screen_set_state(s32 a0);

/* Once the card job is idle, decides, probably for an overwrite question, whether the chosen
   slot may be used without asking (empty slot, a reply already given or request bit 0x4000). If
   so it runs the callback, selects the slot and goes to state 25, otherwise to state 31. */
void func_00465450(void) {
    if (((SaveSelectionState *)&memcard_state)->job_state == 2 && ((SaveSelectionState *)&memcard_state)->queued_job < 0) {
        s32 flag = 0;
        if ((is_online_game == 0 && ((SaveSelectionState *)&memcard_state)->e[D_0021F16C].level == -1) || memcard_screen_reply != 0 ||
            (memcard_request_flags & 0x4000)) {
            flag = 1;
        }
        if (flag) {
            memcard_request_flags &= ~0x4000;
            if (D_0021F158 != 0) {
                ((void (*)(void))D_0021F158)();
                D_0021F158 = 0;
            }
            ((SaveSelectionState *)&memcard_state)->save_slot = D_0021F16C;
            memcard_screen_set_state(0x19);
        } else {
            memcard_screen_set_state(0x1F);
        }
    }
}
