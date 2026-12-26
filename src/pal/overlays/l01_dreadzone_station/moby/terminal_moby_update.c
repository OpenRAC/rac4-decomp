/* cflags: -mvu0-use-vf0-vf2 */
/* PAL version of func_L01_00515C50: frame counts for 50 Hz. */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"
#include "names/pal/levels.h"

extern void terminal_moby_first_update(void *);
extern s32 bonus_goal_try_award(s32, s32 *, s32 *);
extern void prompt_claim_pal(s32, s32, s32);
extern void ui_player_open_menu_page();
extern f32 angle_add_pal(f32, f32);
extern void moby_position_sine_bob(void *, s32 *, s32 *, f32, f32, f32);
extern u8 *D_L01_003660F8[];
extern s32 terminal_opening_class_id;

typedef struct {
    s32 f0;
    u8 pad04[0x18];
} Type1;

extern Type1 D_L01_003B6FB8[];

/* Initialize the object state and notify nearby players. */
void terminal_moby_update(u8 *moby)
{
    s32 *pvars = *(s32 **)(moby + 0xAC);
    u8 **hero_entry;
    u8 *hero;
    s32 count;
    s32 stride;
    s32 mode;
    s32 *f8;
    s32 *fC;
    vu0_q delta[1];

    terminal_moby_first_update(moby);
    if (bonus_goal_try_award(*(s16 *)(moby + 0xBC), pvars, pvars + 1)) {
        moby[0x31] = 1;
        *(u16 *)(moby + 0x34) &= ~1;
        *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        pvars[0] = 1;
        hero_entry = D_L01_003660F8;
        f8 = pvars + 2;
        fC = pvars + 3;
        stride = sizeof(Type1);
        mode = 3;
        hero = D_L01_003660F8[0];
        for (count = 9; count >= 0; count--, hero = *hero_entry) {
            if (hero != 0) {
                vu0_q a = *(vu0_q *)(hero + 0xA0);
                vu0_q b = *(vu0_q *)(moby + 0x10);
                vu0_q bits;
                s32 index;

                __asm__("vsub.xyz %0, %0, %2\n\t"
                        "vmul.xyzw %0, %0, %0\n\t"
                        "vaddy.x %0, %0, %0y\n\t"
                        "qmfc2.ni %1, %0"
                        : "=j"(delta[0]), "=r"(bits) : "j"(a), "0"(b));
                if (vec_x(bits) < 25.0f) {
                    index = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
                    prompt_claim_pal(index, 3, 0x3463);
                    index = (*(s32 (**)(u8 *))(*(u8 **)(hero + 0x14) + 0x4C))(hero);
                    if (*(s32 *)((u8 *)D_L01_003B6FB8 + index * stride) == mode &&
                        (*(u32 *)(*(u8 **)(hero + 0x2F00) + 0x1A4) & 0x10)) {
                        terminal_opening_class_id = *(s16 *)(moby + 0xBC);
                        ui_player_open_menu_page(*(void **)(hero + 0x2F10), 0x1D);
                    }
                }
            }
            hero_entry++;
        }
        *(f32 *)(moby + 0xF8) = angle_add_pal(*(f32 *)(moby + 0xF8), 0.12566371f);
        moby_position_sine_bob(moby, f8, fC, 0.05f, 0.05235988f, *(f32 *)(pvars + 4));
    }
}
