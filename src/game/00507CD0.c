#include "ui_object.h"

char D_00222119 = 0;

UiStoredCallback func_00507CD0(void *table, u32 key)
{
    u8 *keys = (u8 *)table + 8;
    s32 i;
    u32 slot;
    UiStoredCallback deleted;
    table = (u8 *)table + 12;
    i = 0;
    deleted = (UiStoredCallback)&D_00222119;
    slot = key & 7;
    for (; i < 8; i++) {
        u32 offset = (slot & 7) << 3;
        UiStoredCallback value = *(UiStoredCallback *)((u8 *)table + offset);
        if (value == 0) {
            return 0;
        }
        if (*(u32 *)(keys + offset) == key && value != deleted) {
            return value;
        }
        slot += 0x13D573;
    }
    return 0;
}
