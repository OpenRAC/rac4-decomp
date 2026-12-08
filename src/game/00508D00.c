#include "ui_object.h"

u8 D_00222119 = 0;
s32 func_00508D00(UiCallbackTable *a, u32 b, UiStoredCallback c)
{
    if (a->count < 8 && !func_00507CD0(a, b)) {
        s32 i = 0;
        char *values = (char *)a + 12;
        UiStoredCallback sentinel = (UiStoredCallback)&D_00222119;
        char *keys = (char *)a + 8;
        u32 probe = b & 7;
        for (; i < 8; i++, probe += 0x13D573) {
            u32 offset = (probe & 7) * 8;
            UiStoredCallback *slot = (UiStoredCallback *)(values + offset);
            if (!*slot || *slot == sentinel) {
                *slot = c;
                *(u32 *)(keys + offset) = b;
                a->count++;
                return 1;
            }
        }
    }
    return 0;
}
