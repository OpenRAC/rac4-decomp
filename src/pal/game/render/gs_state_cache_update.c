#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

extern u8 gs_state_cache[];

/* Records a GS register value in the state cache and returns whether it has to be sent: 1 when
   it changed, when the cache is inactive or the register is not tracked, 0 when it is the same. */
s32 gs_state_cache_update(s32 arg0, u32 register_number, s64 register_value) {
    s32 base = (s32)gs_state_cache;
    s32 result;
    s64 value;

    if (gs_state_cache[0] != 0) {
        goto dispatch;
    }
    return 1;
dispatch:
    if (register_number == 0x3D) {
        goto case28;
    }
    if (register_number < 0x3E) {
        if (register_number == 8) {
            goto case20;
        }
        if (register_number < 9) {
            if (register_number == 6) {
                goto case40;
            }
            result = 1;
            goto done;
        }
        if (register_number == 0x14) {
            goto case38;
        }
        result = 1;
        goto done;
    }
    if (register_number == 0x47) {
        goto case30;
    }
    if (register_number < 0x48) {
        if (register_number == 0x42) {
            goto case18;
        }
        result = 1;
        goto done;
    }
    if (register_number == 0x4E) {
        goto case48;
    }
    result = 1;
    goto done;
case18:
    value = *(s64 *)(base + 0x18);
    if (value == register_value) {
        goto equal;
    }
    *(s64 *)(base + 0x18) = register_value;
    *(s32 *)(base + 0x4) = -1;
    goto success;
case30:
    value = *(s64 *)(base + 0x30);
    if (value == register_value) {
        goto equal;
    }
    *(s64 *)(base + 0x30) = register_value;
    *(s32 *)(base + 0x4) = -1;
    goto success;
case20:
    value = *(s64 *)(base + 0x20);
    if (value == register_value) {
        goto equal;
    }
    *(s64 *)(base + 0x20) = register_value;
    *(s32 *)(base + 0x8) = -1;
    goto success;
case40:
    value = *(s64 *)(base + 0x40);
    if (value != register_value) {
        goto update40;
    }
    goto equal;
equal:
    return 0;
update40:
    *(s64 *)(base + 0x40) = register_value;
    *(s32 *)(base + 0x10) = 0x7C;
    goto success;
case38:
    if (*(s64 *)(base + 0x38) == register_value) {
        goto equal;
    }
    *(s64 *)(base + 0x38) = register_value;
    goto success;
case48:
    value = *(s64 *)(base + 0x48);
    if (value == register_value) {
        goto equal;
    }
    *(s64 *)(base + 0x48) = register_value;
    goto success;
case28:
    value = *(s64 *)(base + 0x28);
    if (value == register_value) {
        goto equal;
    }
    *(s64 *)(base + 0x28) = register_value;
success:
    result = 1;
done:
    return result;
}
