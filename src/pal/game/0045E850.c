/* cflags: @ee29-01 -O2 -G16 -Wa,-G16 -fno-schedule-insns2 */
#include "common.h"

typedef struct {
    const char *text;
    s16 id;
    u8 pad06[10];
} TextEntry;

extern const TextEntry *D_00221484[];
extern const char D_0021EF60[12];
extern s32 func_0045EB78(s32 id);

/* Return the text for an entry ID or the default string. */
const char *func_0045E850(s32 id)
{
    s32 index = func_0045EB78(id);
    const char *text = D_0021EF60;

    if (index >= 0) {
        text = D_00221484[0][index].text;
    }
    return text;
}
