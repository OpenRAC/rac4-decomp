/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct Type2 {
    s32 f0;
    s32 f4;
} Type2;

typedef struct Type1 {
    s32 key_length;
    s32 key;
} Type1;

typedef struct {
    u8 pad0[0x14];
    s32 state;
    s32 pad18;
    Type2 *hmac_context;
} Menu;

extern s32 evp_digest_init(s32 arg0, s32 arg1);
extern s32 hmac_init(Type2 *arg0, void *arg1, s32 arg2, s32 arg3);

/* Sends the optional payload through the menu's object when in state 3; returns an error code. */
s32 crypto_hmac_begin(Menu *menu, Type1 *data) {
    s32 result = 0;

    if (evp_digest_init(menu->hmac_context->f4, menu->hmac_context->f0) == 0) {
        result = 0x2711;
    } else if (menu->state == 3) {
        void *p = 0;
        u32 size = 0;

        if (data != 0) {
            size = data->key_length;
            if (size >= 0x41) {
                result = 0x2726;
                goto done;
            }
            p = (void *)data->key;
        }
        result = 0;
        if (hmac_init(menu->hmac_context, p, size, menu->hmac_context->f0) == 0) {
            result = 0x2711;
        }
    }
done:
    return result;
}
