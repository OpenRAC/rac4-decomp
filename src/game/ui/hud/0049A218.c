/* cflags: -G16 -fno-rerun-cse-after-loop */
#include "common.h"
#include "names/game.h"
typedef struct {
    void (*init)(void);
    void (*enable)(s32 context);
    void (*disable)(s32 context);
} ContextEntry;

extern u8 D_00306D20[];
extern ContextEntry D_003D8DE0[];

extern s32 D_00221578[3];
extern void fill_words(void *, s32, s32);
extern void func_0049A1A8(void);

/* Clear the four contexts and run the initializers before setting the wanted masks. */
void func_0049A218(void)
{
    s32 i;

    fill_words(D_00306D20, 0, 0x40);
    fill_words(D_00221578, 0, 0xC);
    for (i = 0; i < 11; i++) {
        if (D_003D8DE0[i].init) {
            D_003D8DE0[i].init();
        }
    }
    func_0049A1A8();
}
