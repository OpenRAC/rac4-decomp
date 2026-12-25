#include "common.h"
#include "names/game.h"

extern s32 func_004E6FA0(s32 *);
extern void func_00497980(s32);
extern void func_004D5678(s32);
extern const char *text_get(s32);
extern void func_0049E790(s32, const char *, void (*)(s32), s32, s32, s32, s32, f32);
extern s32 D_0031CCC4[];

/* Acts on the highlighted shop entry: buys at once when it costs nothing, opens a confirmation
   message box when it has a price, or plays the refusal sound. */
void func_004D57B8(void)
{
    s32 index;
    s32 *p;
    s32 *entry;
    const char *prompt;

    if (D_0031CCC4[20] == 0) {
        return;
    }
    index = D_0031CCC4[21];
    if (index < 0) {
        p = 0;
    } else {
        p = (s32 *)(D_0031CCC4[13] + index * 24);
    }
    entry = (s32 *)p[2];
    if (func_004E6FA0(entry) == 0) {
        goto fallback;
    }
    if (entry[2] <= 0) {
        func_004D5678(1);
        return;
    }
    prompt = text_get(0x8D0);
    func_0049E790(4, prompt, func_004D5678, 3, 0, 0, 0, -1.0f);
    return;

fallback:
    func_00497980(4);
}
