#include "common.h"

extern s32 func_01EC94C0(void *arg0);

/* Update callback for a replicated object: unless the third argument is -2, looks the object up
   and sets that argument's bit in the word at +0xB4 of its data. */
void func_0015F1D0(s32 arg0, s32 arg1, s32 field) {
    void *object;
    u8 *data;

    if (field != -2) {
        object = 0;
        if (func_01EC94C0(&object) == 0) {
            data = *(u8 **)((u8 *)object + 0x1C);
            *(s32 *)(data + 0xB4) = *(s32 *)(data + 0xB4) | (1 << field);
        }
    }
}
