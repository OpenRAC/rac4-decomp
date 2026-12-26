/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/net.h"

typedef struct WebInputMethods WebInputMethods;
typedef struct WebInput {
    u8 pad0[0x70];
    s32 active_codes[0x1A];
    WebInputMethods *methods;
} WebInput;

struct WebInputMethods {
    u8 pad0[0xC];
    s32 (*is_button_down)(WebInput *, s32, u16);
    u8 pad10[0x4];
    s32 (*f14)(WebInput *, s32);
    s32 (*f18)(WebInput *, s32);
    s32 (*f1C)(WebInput *, s32);
    s32 (*f20)(WebInput *, s32);
};

/* Returns the state of action `action`: a signed value up to 127 for the direction actions (from a
   button or an analog stick code), else 0 or 1. */
u32 web_input_get_action(s32 input, s32 pad, s32 action) {
    WebInput *obj = (WebInput *)input;
    s32 value = 0;

    switch (action) {
    case 4:
    case 8:
        if (obj->active_codes[action] == 0x10000) {
            value = obj->methods->f20(obj, pad);
            if (value > 0) {
                value = 0;
            }
        } else if (obj->active_codes[action] == 0x20000) {
            value = obj->methods->f1C(obj, pad);
            if (value > 0) {
                value = 0;
            }
        } else if (obj->methods->is_button_down(obj, pad, obj->active_codes[action]) != 0) {
            value = -0x7F;
        }
        break;
    case 5:
    case 9:
        if (obj->active_codes[action] == 0x10000) {
            value = obj->methods->f20(obj, pad);
            if (value < 0) {
                value = 0;
            }
        } else if (obj->active_codes[action] == 0x20000) {
            value = obj->methods->f1C(obj, pad);
            if (value < 0) {
                value = 0;
            }
        } else if (obj->methods->is_button_down(obj, pad, obj->active_codes[action]) != 0) {
            value = 0x7F;
        }
        break;
    case 6:
    case 10:
    case 12:
    case 14:
        if (obj->active_codes[action] == 0x10000) {
            value = obj->methods->f18(obj, pad);
            if (value > 0) {
                value = 0;
            }
        } else if (obj->active_codes[action] == 0x20000) {
            value = obj->methods->f14(obj, pad);
            if (value > 0) {
                value = 0;
            }
        } else if (obj->methods->is_button_down(obj, pad, obj->active_codes[action]) != 0) {
            value = -0x7F;
        }
        break;
    case 7:
    case 11:
    case 13:
    case 15:
        if (obj->active_codes[action] == 0x10000) {
            value = obj->methods->f18(obj, pad);
            if (value < 0) {
                value = 0;
            }
        } else if (obj->active_codes[action] == 0x20000) {
            value = obj->methods->f14(obj, pad);
            if (value < 0) {
                value = 0;
            }
        } else if (obj->methods->is_button_down(obj, pad, obj->active_codes[action]) != 0) {
            value = 0x7F;
        }
        break;
    default:
        value = obj->methods->is_button_down(obj, pad, obj->active_codes[action]) != 0;
        break;
    }
    return value;
}
