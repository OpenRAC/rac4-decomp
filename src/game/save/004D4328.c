#include "common.h"
#include "names/game.h"
#include "names/game_data.h"
#include "names/resident_data.h"

typedef struct Pad {
    u8 pad0[0x1A4];
    s32 buttons;
} Pad;

typedef struct Card {
    u8 pad0[0x8];
    s32 state;
    u8 padC[0x4];
    s32 result;
} Card;

extern Pad *D_0021DDCC;
extern Card memcard_state;
extern u8 D_0021EE18;
extern u8 D_0021EE19;
extern u8 D_002213E0;
s32 card_screen_step = 0;
extern s32 memcard_screen_get_state(void);
extern void func_00465F10(s32);
extern void func_00465C10(s32, s32, s32, s32);
extern void func_00465DF8(s32);
extern void func_0047F768(s32, s32);
extern void memcard_screen_set_state(s32);
extern void func_004661D8(void);
extern void func_004E5550(void);
extern s32 func_00465E80(s32);

// Handles the buttons while a memory-card message is shown: for each card
// state it starts the next card step, closes the message or moves on.
void func_004D4328(void)
{
    s32 b;

    switch (memcard_screen_get_state()) {
    case 3:
        if (D_0021DDCC->buttons & 0x40) {
            func_00465F10(3);
            card_screen_step++;
        }
        break;
    case 8:
        b = D_0021DDCC->buttons;
        if (b & 0x20) {
            func_00465C10(5, 0, 0, 0);
        } else if (b & 0x10) {
            if (D_0021EE19) {
                func_004E5550();
            } else {
                func_00465F10(2);
                func_00465DF8(1);
                func_00465DF8(3);
                if (!D_0021EE18) {
                    func_0047F768(6, 0);
                }
            }
        }
        break;
    case 15:
        b = D_0021DDCC->buttons;
        if (b & 0x20) {
            break;
        }
        if (!(b & 0x10)) {
            break;
        }
        if (D_0021EE19) {
            func_004E5550();
        } else {
            func_00465DF8(0);
            func_00465F10(2);
            if (!D_0021EE18) {
                card_screen_step++;
            }
        }
        break;
    case 22:
        if (D_0021DDCC->buttons & 0x40) {
            func_00465DF8(0);
            func_00465F10(3);
            /* Both arms are the same, but retail still loads D_0021EE18 here
               (into a delay slot). The original arms probably differed only
               in code compiled out of this build. */
            if (D_0021EE18) {
                card_screen_step++;
            } else {
                card_screen_step++;
            }
        }
        break;
    case 19:
    case 20:
    case 24:
        if (memcard_state.state != 2) {
            func_004E5550();
        } else {
            s32 v = memcard_state.result;

            if (v == 0) {
                memcard_screen_set_state(11);
            } else if (v == -1) {
                memcard_state.result = 0;
                memcard_screen_set_state(11);
            } else if (v == -2) {
                memcard_screen_set_state(7);
            } else {
                memcard_screen_set_state(14);
            }
            card_screen_step++;
        }
        break;
    case 14:
        if (!D_002213E0) {
            break;
        }
    case 4:
    case 5:
    case 7:
        if (D_0021DDCC->buttons & 0x40) {
            func_00465DF8(0);
            card_screen_step++;
        }
        break;
    case 21:
        if (D_0021EE18 && !D_002213E0) {
            if (D_0021DDCC->buttons & 0x40) {
                func_004661D8();
                func_00465DF8(0);
                func_004E5550();
            }
        } else if (D_0021EE19) {
            if (D_0021DDCC->buttons & 0x40) {
                func_004E5550();
            }
        } else if (D_0021DDCC->buttons & 0x40) {
            func_00465DF8(0);
            card_screen_step++;
        }
        break;
    case 26:
    case 27:
        b = D_0021DDCC->buttons;
        if (b & 0x40) {
            func_004661D8();
            func_00465F10(3);
            func_004E5550();
        } else if (b & 0x10) {
            func_00465F10(3);
            card_screen_step++;
        }
        break;
    case 6:
        if (D_0021EE18 && !D_002213E0) {
            if (D_0021DDCC->buttons & 0x40) {
                func_004661D8();
                func_00465DF8(0);
                func_004E5550();
            }
            if (D_0021DDCC->buttons & 0x10) {
                func_00465DF8(0);
                func_00465F10(2);
                card_screen_step++;
            }
        } else if (D_0021EE18) {
            if (D_0021DDCC->buttons & 0x40) {
                func_00465DF8(0);
                func_00465F10(2);
                card_screen_step++;
            }
        } else if (D_0021EE19) {
            if (D_0021DDCC->buttons & 0x20) {
                func_004E5550();
            }
        } else if (D_0021DDCC->buttons & 0x40) {
            func_00465DF8(0);
            func_00465F10(2);
            card_screen_step++;
        }
        break;
    case 1:
    case 11:
    case 18:
        if (!func_00465E80(1) && !func_00465E80(3)) {
            card_screen_step++;
        }
        break;
    case 30:
        break;
    }
}
