/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
} Type2;

typedef struct Type1 {
    s32 f0;
    s32 f4;
} Type1;

typedef struct {
    u8 pad0[0x14];
    s32 f14;
    s32 pad18;
    Type2 *f1C;
} Menu;

extern s32 func_L00_00519490(s32 arg0, s32 arg1);
extern s32 hmac_init(Type2 *arg0, void *arg1, s32 arg2, s32 arg3);

/* Sends the optional payload through the menu's object when in state 3; returns an error code. */
s32 func_L00_00517818(Menu *menu, Type1 *data) {
    s32 result = 0;

    if (func_L00_00519490(menu->f1C->f4, menu->f1C->f0) == 0) {
        result = 0x2711;
    } else if (menu->f14 == 3) {
        void *p = 0;
        u32 size = 0;

        if (data != 0) {
            size = data->f0;
            if (size >= 0x41) {
                result = 0x2726;
                goto done;
            }
            p = (void *)data->f4;
        }
        result = 0;
        if (hmac_init(menu->f1C, p, size, menu->f1C->f0) == 0) {
            result = 0x2711;
        }
    }
done:
    return result;
}
