#include "pal/menu_handoff.h"

s32 D_0022168C = 0;

s32 func_L00_005D96A0(void);

/* On query 0xB, open menu page 6 and return 1; on 0x12 publish 1 and return 1; otherwise 0. */
s32 func_L00_0075A970(PalMenuHandoffChild *obj) {
    PalMenuHandoffMethods *methods;
    s32 *slot;

    if (func_L00_005D96A0() == 0xB) {
        func_0047FEB0(0x10, 1, 4, 0, 0);
        slot = &D_0021DF08;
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
