#include "common.h"

typedef s32 (*ActionCallback)(s32);
extern ActionCallback *func_L00_005DEBD0(s32, s32, s32);

/* Calls the fourth function of the class 0x266E interface table with the argument and returns
   its result, or 0. */
s32 func_L41_004174C8(s32 arg0) {
    s32 value = 0;
    ActionCallback *interface_table = func_L00_005DEBD0(0x266E, 0, 0x18);
    if (interface_table != NULL) {
        ActionCallback callback = interface_table[3];
        if (callback != NULL) {
            value = callback(arg0);
        }
    }
    return value;
}
