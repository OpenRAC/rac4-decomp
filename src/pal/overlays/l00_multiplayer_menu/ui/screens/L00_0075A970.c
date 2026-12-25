#include "pal/menu_handoff.h"
#include "pal/card_state_001719C8.h"

s32 D_0022168C = 0;

s32 func_L00_005D96A0(void);

/* On query 0xB, open menu page 6 and return 1; on 0x12 publish 1 and return 1; otherwise 0. */
s32 func_L00_0075A970(PalMenuHandoffChild *obj) {
    PalMenuHandoffMethods *methods;
    s32 *slot;

    if (func_L00_005D96A0() == 0xB) {
        func_0047FEB0(0x10, 1, 4, 0, 0);
        slot = &D_L00_0021DF08;
        *slot = 6;
        methods = obj->methods;
        methods->refresh(obj);
        return 1;
    }
    if (func_L00_005D96A0() == 0x12) {
        D_0022168C = 1;
        return 1;
    }
    return 0;
}

/* Choose the posted menu code from the card words and the query, opening page 6 only for query 1. */
void func_L00_00759B58(PalMenuHandoffChild *page) {
    PalCardState *card;
    s32 *slot;

    card = D_001719C8;
    if (card->f08 != 2) {
        D_0022168C = 3;
    } else if (card->f10 != 0) {
        D_0022168C = 1;
    } else if (func_L00_005D96A0() == 0x12) {
        D_0022168C = 1;
    } else if (func_L00_005D96A0() != 1) {
        D_0022168C = 3;
    } else {
        func_0047FEB0(0x10, 1, 3, 0, 0);
        slot = &D_L00_0021DF08;
        *slot = 6;
        page->methods->refresh(page);
        D_0022168C = 3;
    }
}
