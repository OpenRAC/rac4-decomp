/* cflags: -mno-split-addresses */
#include "pal/l00_menu_layout.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"

extern s32 mp_preview_model_count;
extern s32 mp_preview_model_classes[4];
extern void *D_L00_00223368[4];
extern void *rand_below(s32);
extern void func_0046D668(void);
extern void func_0046D6A8(s32, s32, s32, s32);
extern void func_L00_0071BB10(s32, s32, s32, f32, f32, f32);

/* Empties the four preview model slots, sets the HUD model window and places the first model. */
void func_L00_0071B998(f32 x, f32 y, f32 z, s32 a, s32 b, s32 c, s32 d, s32 e, s32 f)
{
    s32 i;
    mp_preview_model_count = 0;
    for (i = 0; i < 4; i++) {
        mp_preview_model_classes[i] = -1;
        D_L00_00223368[i] = rand_below(40);
    }
    func_0046D668();
    func_0046D6A8(c, d, e, f);
    func_L00_0071BB10(0, a, b, x, y, z);
}
