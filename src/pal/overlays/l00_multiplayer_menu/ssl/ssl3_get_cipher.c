/* cflags: @ee29 -O2 -G0 */
#include "pal/menu_dispatch.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0xB8];
    s32 fB8;
} MenuQueryState;

typedef struct {
    u8 pad00[0x38];
    s32 f38;
    u8 pad3C[0x18];
    MenuQueryState *state;
} MenuQuery;

extern PalMenuDispatchRecord ssl3_cipher_table[];

PalMenuDispatchRecord *ssl3_get_cipher(u32 index)
{
    if (index < 0x23)
        return &ssl3_cipher_table[0x22 - index];
    return NULL;
}

s32 ssl3_pending(MenuQuery *object)
{
    if (object->f38 == 0xF1)
        return 0;
    return object->state->fB8;
}
