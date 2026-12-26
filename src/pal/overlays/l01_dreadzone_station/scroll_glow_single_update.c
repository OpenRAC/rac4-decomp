/* cflags: -O2 -G8 */
#include "pal/moby_color_vars.h"
#include "names/pal/levels.h"

extern u8 D_L01_00221AF0[];
void *D_L01_00221B00 = D_L01_00221AF0;
u32 D_L01_00221B04 = 0x7F804020;
u32 D_L01_00221B08 = 0x00804020;
f32 D_L01_00221B10[2] __attribute__((aligned(8))) = { 1.0f, 0.0f };
f32 D_L01_00221B18[2] __attribute__((aligned(8))) = { 6.0f, 0.0f };
f32 D_L01_00221B20[2] __attribute__((aligned(8))) = { 4.0f, 0.0f };

extern s32 moby_pool_release(void *object);
extern void moby_scroll_glow_queue(u8 *obj);

/* Initialise a station block the first time, then always run the second update. */
void scroll_glow_single_update(u8 *obj)
{
    PalMobyColorVars *block;

    block = *(PalMobyColorVars **)(obj + 0xAC);
    if (obj[0x20] == 0) {
        obj[0x20] = 1;
        pal_init_moby_color_vars(block, D_L01_00221B10, D_L01_00221B18, 1,
            &D_L01_00221B00, &D_L01_00221B04, &D_L01_00221B08, D_L01_00221B20);
        moby_pool_release(obj);
    }
    moby_scroll_glow_queue(obj);
}
