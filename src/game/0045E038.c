/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 -fno-schedule-insns2 */
/* C from the PAL source src/pal/game/0045E850.c (same code), renamed to the US addresses retail uses. */
#include "common.h"

typedef struct {
    const char *text;
    s16 id;
    u8 pad06[10];
} TextEntry;

extern const TextEntry *D_00221384[];
extern const char D_0021EEE0[12];
extern s32 func_0045E360(s32 id);

/* Return the text for an entry ID or the default string. */
const char *func_0045E038(s32 id)
{
    s32 index = func_0045E360(id);
    const char *text = D_0021EEE0;

    if (index >= 0) {
        text = D_00221384[0][index].text;
    }
    return text;
}
