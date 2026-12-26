/* cflags: -O2 -G8 -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"
typedef struct {
    u8 *obj;
    s32 color;
    s32 kind;
    f32 fade;
    u8 pad10[16];
} DeathEntry;
typedef struct { s32 first, second; } DeathColorPair;
extern DeathEntry dying_moby_list[];
extern s32 dying_moby_count_pal;

f32 dying_moby_fade_rate = 1.0f;
DeathColorPair dying_moby_green_death_colors = {0x0D300D, 0x102510};
DeathColorPair dying_moby_blue_death_colors = {0xFF8040, 0x8F1010};
DeathColorPair dying_moby_orange_death_colors = {0x407FFF, 0x0020FF};
DeathColorPair dying_moby_pink_death_colors = {0xA0A0FF, 0x1515FF};
DeathColorPair dying_moby_magenta_death_colors = {0xDE5CED, 0xE01FC8};
extern void func_00476080(f32 *, f32, f32);
extern int camera_test_sphere(vu0_q, f32, f32 *);
extern void moby_spawn_death_sparks(u8 *, DeathColorPair *, s32, f32, s32);
extern u8 **moby_get_linked_moby_vars(u8 *);
extern void moby_set_rgb_pal(u8 *, s32, s32, s32);
extern void moby_spawn_death_flames(u8 *, DeathColorPair *, f32);
extern void dying_moby_emit_puffs(u8 *);
extern void dying_moby_emit_puffs_second_textures(u8 *);
extern void death_entry_apply_fade(s32, s32);
extern void moby_delete_pal(u8 *);
static __inline__ void death_entry_finish(s32 i, u8 *obj) {
    if (*(void (**)(u8 *))dying_moby_list[i].pad10 != 0) {
        s32 c = dying_moby_list[i].color;
        moby_set_rgb_pal(obj, c & 0xFF, (c >> 8) & 0xFF, (c >> 16) & 0xFF);
        obj[0x23] = 0x80;
        *(u16 *)(obj + 0x34) &= ~2;
        (*(void (**)(u8 *))dying_moby_list[i].pad10)(obj);
    } else {
        moby_delete_pal(obj);
    }
    {
        s32 n = dying_moby_count_pal;
        dying_moby_count_pal = n - 1;
        dying_moby_list[i] = *(dying_moby_list + n - 1);
    }
}

/* Fades out every dying object in the list, tints it by its kind, then removes it. */
void dying_moby_list_update(void) {
    s32 i;
    u8 *moby;
    f32 *fade;
    DeathColorPair *colors;
    vu0_q bounds;
    vu0_q w;
    u8 **linked_moby;

    for (i = 0; i < dying_moby_count_pal; i++) {
        switch (dying_moby_list[i].kind) {
        case 0: case 1: case 2: case 6: case 7:
            moby = dying_moby_list[i].obj;
            if (dying_moby_list[i].fade != 0.0f) {
                colors = 0;
                func_00476080(&dying_moby_list[i].fade, 0.0f, dying_moby_fade_rate * 0.020000001f);
                bounds = vu0_set_w(*(vu0_q *)(moby + 0x10), vu0_w_const(0x40A0));
                switch (dying_moby_list[i].kind) {
                case 0: colors = &dying_moby_orange_death_colors; break;
                case 1: colors = &dying_moby_blue_death_colors; break;
                case 2: colors = &dying_moby_pink_death_colors; break;
                case 6: colors = &dying_moby_magenta_death_colors; break;
                case 7: colors = &dying_moby_green_death_colors; break;
                }
                if (camera_test_sphere(bounds, 96.0f, NULL) >= 0) {
                    moby_spawn_death_sparks(moby, colors, 0, dying_moby_list[i].fade, dying_moby_list[i].kind);
                    linked_moby = moby_get_linked_moby_vars(moby);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        moby_spawn_death_sparks(*linked_moby, colors, 0, dying_moby_list[i].fade, dying_moby_list[i].kind);
                    }
                }
                death_entry_apply_fade(i, colors[1].first);
                break;
            }
            death_entry_finish(i, moby);
            break;
        case 3:
            moby = dying_moby_list[i].obj;
            fade = &dying_moby_list[i].fade;
            if (*fade != 0.0f) {
                func_00476080(fade, 0.0f, dying_moby_fade_rate * 0.020000001f);
                moby_spawn_death_flames(moby, &dying_moby_blue_death_colors, *fade);
                death_entry_apply_fade(i, dying_moby_blue_death_colors.second);
                break;
            }
            death_entry_finish(i, moby);
            break;
        case 4:
            moby = dying_moby_list[i].obj;
            fade = &dying_moby_list[i].fade;
            if (*fade != 0.0f) {
                func_00476080(fade, 0.0f, dying_moby_fade_rate * 0.020000001f);
                if (0.9f <= *fade) {
                    ((void (*)(u8 *, DeathColorPair *, f32))dying_moby_emit_puffs)(moby, &dying_moby_blue_death_colors, *fade);
                    linked_moby = moby_get_linked_moby_vars(moby);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))dying_moby_emit_puffs)(*linked_moby, &dying_moby_blue_death_colors, *fade);
                    }
                }
                death_entry_apply_fade(i, dying_moby_blue_death_colors.second);
                break;
            }
            death_entry_finish(i, moby);
            break;
        case 5:
            moby = dying_moby_list[i].obj;
            fade = &dying_moby_list[i].fade;
            if (*fade != 0.0f) {
                func_00476080(fade, 0.0f, dying_moby_fade_rate * 0.020000001f);
                if (0.9f <= *fade) {
                    ((void (*)(u8 *, DeathColorPair *, f32))dying_moby_emit_puffs_second_textures)(moby, &dying_moby_blue_death_colors, *fade);
                    linked_moby = moby_get_linked_moby_vars(moby);
                    if (linked_moby != 0 && *linked_moby != 0) {
                        ((void (*)(u8 *, DeathColorPair *, f32))dying_moby_emit_puffs_second_textures)(*linked_moby, &dying_moby_blue_death_colors, *fade);
                    }
                }
                death_entry_apply_fade(i, dying_moby_blue_death_colors.second);
                break;
            }
            death_entry_finish(i, moby);
            break;
        }
    }
}
