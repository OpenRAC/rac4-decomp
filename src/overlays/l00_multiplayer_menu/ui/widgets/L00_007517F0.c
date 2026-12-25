#include "common.h"
#include "names/levels.h"

extern s32 mp_message_type_register(s32 arg0, s32 arg1, s32 arg2);
extern void mp_message_type_allow_mode(s32 arg0, s32 arg1);
extern void func_L00_00751980(void);
extern s32 D_00223408;

// Registers func_L00_00751980 with `mp_message_type_register` and stores the handle it returns.
void func_L00_007517F0(void) {
    s32 temp_v0;

    temp_v0 = mp_message_type_register(func_L00_00751980, 0, 0);
    D_00223408 = temp_v0;
    mp_message_type_allow_mode(temp_v0, 1);
}
