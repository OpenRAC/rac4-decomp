#include "common.h"

typedef struct Tint {
    s16 timer;
    s16 kind;
    s32 color;
    u32 original;
} Tint;

Tint *func_00477870(u8 *object)
{
    u8 *state;

    if (object == NULL || (state = *(u8 **)(object + 0xAC)) == NULL) {
        return NULL;
    }
    if ((*(u16 *)(object + 0x34) & 0x20) == 0) {
        return NULL;
    }
    return *(Tint **)(state + 0x34);
}
