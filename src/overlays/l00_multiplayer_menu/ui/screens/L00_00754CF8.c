#include "common.h"
#include "names/resident_data.h"

typedef struct HandoffChild HandoffChild;
typedef struct {
    u8 pad[0x140];
    void (*refresh)(HandoffChild *);
} HandoffMethods;

struct HandoffChild {
    u8 pad[0x58];
    HandoffMethods *methods;
};

typedef struct {
    u8 pad0[0x8];
    s32 f08;
    u8 padC[0x4];
    s32 f10;
} CardState;

extern CardState memcard_state;
extern s32 D_0021DE80;
s32 D_002215CC = 0;

s32 func_L00_005D6FC8(void);
void func_0047F568(s32, s32, s32, s32, s32);

/* Picks the next step from the memory card state and writes it to D_002215CC (1 or 3). When the
   card is ready it also requests game state 0x10 and calls the page's refresh method. */
void func_L00_00754CF8(HandoffChild *page) {
    CardState *card;
    s32 *menu_state;

    card = &memcard_state;
    if (card->f08 != 2) {
        D_002215CC = 3;
    } else if (card->f10 != 0) {
        D_002215CC = 1;
    } else if (func_L00_005D6FC8() == 0x12) {
        D_002215CC = 1;
    } else if (func_L00_005D6FC8() != 1) {
        D_002215CC = 3;
    } else {
        func_0047F568(0x10, 1, 3, 0, 0);
        menu_state = &D_0021DE80;
        *menu_state = 6;
        page->methods->refresh(page);
        D_002215CC = 3;
    }
}
