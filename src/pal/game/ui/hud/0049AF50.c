/* cflags: -G16 -fno-rerun-cse-after-loop */
#include "pal/context_entries.h"
#include "names/pal/game.h"

extern s32 D_00221678[3];
extern void fill_words(void *, s32, s32);
extern void func_0049A1A8(void);

/* Clear the four contexts and run the initializers before setting the wanted masks. */
void func_0049AF50(void)
{
    s32 i;

    fill_words(D_00306E20, 0, 0x40);
    fill_words(D_00221678, 0, 0xC);
    for (i = 0; i < 11; i++) {
        if (D_003D8E40[i].init) {
            D_003D8E40[i].init();
        }
    }
    func_0049A1A8();
}
