/* cflags: -G16 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    u8 pad0[8];
    s32 texture;
    s32 color;
    s32 blend_mode;
    s32 f14;
} SceneScreenPicture;

typedef struct {
    u128 m[4];
    u8 pad40[0x40];
} Type2;

typedef struct {
    u128 *m;
    s32 *colors;
    void *tex;
} Type3;

typedef struct {
    u8 pad0[0x30];
    u8 has_flash;
    u8 f31;
    u8 has_glint;
} Type4;

u8 D_0021E284 = 0;
s32 scene_screen_entry_count = 0;
Type2 *scene_screen_extra_matrices = 0;
extern SceneScreenPicture *scene_screen_picture;
extern Type3 quad_draw_context_full;
extern u128 scene_screen_picture_corners[];
extern u8 quad_texcoord_sets[];
extern Type4 scene_screen[];
extern void gs_set_texture(void *context, s32 texture);
extern void gs_set_blend_mode(void *, s32, s32, s32);
extern u32 scene_screen_get_tint(u8 *p);
extern void copy_aligned(void *, const void *, u32);
extern void draw_buffers_submit_quad(void *p, s32 flags);
extern void scene_screen_draw_glint(u8 *p, u128 *m, s32 a2);
extern void scene_screen_draw_flash(u8 *p);

static inline u8 *entry(u8 *table, s32 i)
{
    return table + i * 0x20;
}

static inline void set_color(s32 color)
{
    quad_draw_context_full.colors[0] = color;
    quad_draw_context_full.colors[1] = color;
    quad_draw_context_full.colors[2] = color;
    quad_draw_context_full.colors[3] = color;
}

static inline void set_matrix(u128 *m)
{
    quad_draw_context_full.m[0] = m[0];
    quad_draw_context_full.m[1] = m[1];
    quad_draw_context_full.m[2] = m[2];
    quad_draw_context_full.m[3] = m[3];
}

// Draw the item `scene_screen` once with entry 0 of `scene_screen_picture` and the matrix `scene_screen_picture_corners`, then once more per
// extra entry i with the i-th matrix of `scene_screen_extra_matrices`: set texture and blend from the entry, fill the four colours
// with the entry colour (or `scene_screen_get_tint`'s), copy entry 5 (flag D_0021E284 set) or 3 of `quad_texcoord_sets` into
// the context texture slot, load the matrix, flush, then draw the optional parts. Clears D_0021E284.
void scene_screen_draw(void)
{
    s32 i;

    gs_set_texture(&quad_draw_context_full, scene_screen_picture[0].texture);
    gs_set_blend_mode(&quad_draw_context_full, scene_screen_picture[0].blend_mode, 1, 1);
    if (scene_screen_picture[0].color != 0) {
        set_color(scene_screen_picture[0].color);
    } else {
        set_color(scene_screen_get_tint((u8 *)scene_screen));
    }
    if (D_0021E284 != 0) {
        copy_aligned(quad_draw_context_full.tex, entry(quad_texcoord_sets, 5), 0x20);
    } else {
        copy_aligned(quad_draw_context_full.tex, entry(quad_texcoord_sets, 3), 0x20);
    }
    set_matrix(scene_screen_picture_corners);
    draw_buffers_submit_quad(&quad_draw_context_full, 1);
    if (scene_screen[0].has_glint != 0) {
        scene_screen_draw_glint((u8 *)scene_screen, scene_screen_picture_corners, 0);
    }
    if (scene_screen[0].has_flash != 0) {
        set_matrix(scene_screen_picture_corners);
        scene_screen_draw_flash((u8 *)scene_screen);
    }
    if (scene_screen_entry_count > 1) {
        for (i = 1; i < scene_screen_entry_count; i++) {
            gs_set_texture(&quad_draw_context_full, scene_screen_picture[i].texture);
            gs_set_blend_mode(&quad_draw_context_full, scene_screen_picture[i].blend_mode, 1, 1);
            if (scene_screen_picture[i].color != 0) {
                set_color(scene_screen_picture[i].color);
            } else {
                set_color(scene_screen_get_tint((u8 *)scene_screen));
            }
            if (D_0021E284 != 0) {
                copy_aligned(quad_draw_context_full.tex, entry(quad_texcoord_sets, 5), 0x20);
            } else {
                copy_aligned(quad_draw_context_full.tex, entry(quad_texcoord_sets, 3), 0x20);
            }
            set_matrix(scene_screen_extra_matrices[i].m);
            draw_buffers_submit_quad(&quad_draw_context_full, 1);
            if (scene_screen[0].has_glint != 0) {
                scene_screen_draw_glint((u8 *)scene_screen, scene_screen_extra_matrices[i].m, 0);
            }
            if (scene_screen[0].has_flash != 0) {
                set_matrix(scene_screen_extra_matrices[i].m);
                scene_screen_draw_flash((u8 *)scene_screen);
            }
        }
    }
    D_0021E284 = 0;
}
