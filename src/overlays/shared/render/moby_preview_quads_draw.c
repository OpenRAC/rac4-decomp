/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"
#include "names/resident_data.h"

typedef struct {
    u8 pad0[0x34];
    u16 flags;
    u8 pad36[2];
    u64 command;
    u8 pad40[0xC0];
} Object;
typedef struct {
    vu0_q pos;
    f32 rotation_x, rotation_y, rotation_z, w;
    vu0_q *vertices;
    f32 su, sv;
    s32 quad_count;
    u8 f30, f31, f32_;
    u8 pad33[0x3C - 0x33];
    Object *mobys[4];
} PreviewScene;
typedef struct { u8 pad[0x98]; PreviewScene *scene; } Holder;
typedef struct { vu0_q rows[4]; } Matrix;
typedef struct {
    vu0_q pos, pad;
    Matrix matrix;
} Camera;
typedef union { u32 word[4]; vu0_q vector; } Vector;
typedef struct { u8 pad[0xB0]; f32 zoom; } Display;
typedef struct { f32 u, v; } St;
typedef struct { vu0_q *pos; u32 *color; St *st; } Quad;

extern Holder scripted_scene_l00;
extern Object *moby_array;
extern s32 D_002224AC, D_002224A8;
extern Camera camera_position_l00;
extern Display view_projection_state_l00;
extern vu0_q preview_light_vectors[];
extern Quad quad_draw_context;
extern u8 screen_effects_gs_state_cache_l00[];
Vector preview_light_color = {{0x3F333333, 0x3F333333, 0x3F333333, 0xBEB33333}};
Vector preview_second_light_color = {{0, 0, 0, 0}};
Vector preview_light_direction = {{0xBF13B646, 0xBF13B646, 0xBF13B646, 0}};
Vector preview_second_light_direction = {{0, 0, 0, 0}};
f32 quad_corner_x_offsets_l00[4] = {-0.5f, -0.5f, 0.5f, 0.5f};
f32 quad_corner_y_offsets_l00[4] = {0.5f, -0.5f, 0.5f, -0.5f};
u64 offscreen_target_tex0_l00 = 0x25256925ULL;

extern void func_L00_00599918(void);
extern void func_L00_00599920(void);
extern void moby_draw_begin(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_pack_render_fields(Object *, u32, u64, u64, u64);
extern void moby_draw_list(s32, s32, s32);
extern void mem_copy_quadword_pairs(void *, const void *, s32);
extern void moby_preview_target_prepare(s32, s32, s32, f32);
extern void func_0013C478(Matrix *);
extern void matrix_rotate_x(Matrix *, Matrix *, f32);
extern void matrix_rotate_y(Matrix *, Matrix *, f32);
extern void matrix_rotate_z(Matrix *, Matrix *, f32);
extern void camera_build_view_matrices(void);
extern void gfx_put_draw_env_level(void);
extern void view_setup_projection(void);
extern void gs_add_register_write(s32, u64, s32);
extern void func_L00_00679408(void);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void gs_state_cache_begin(void *);
extern void gs_state_cache_end(void *);
extern void gs_set_tex0_cached(Quad *, u64);
extern void gs_set_blend_mode(Quad *, s32, s32, s32);
extern u32 scene_screen_get_tint(PreviewScene *);
extern void draw_buffers_submit_quad(Quad *, s32);
extern void scene_screen_draw_glint(PreviewScene *, vu0_q *, u64);
extern void texture_uploads_frame_begin(s32);
extern void scene_screen_draw_flash(PreviewScene *);
extern void dma_close_draw_section(void);
extern void moby_draw_all(void);

/* Draws up to four mobys of the current preview scene with the scene's own camera and fixed
   lighting, restores the game camera, then draws the scene's textured quads; a single moby is
   drawn directly, several are copied into a temporary batch. */
void moby_preview_quads_draw(void)
{
    Object moby_batch[4];
    Matrix saved_camera_matrix, view_matrix;
    vu0_q saved_camera_position;
    f32 saved_zoom;
    PreviewScene *scene;
    Object *moby, *batch_next;
    s32 i, moby_count;

    {
        s32 j;
        for (j = 3; j != -1; j--) {}
    }
    func_L00_00599918();
    scene = scripted_scene_l00.scene;
    if (scene) {
        moby_count = 0;
        moby_draw_begin();
        moby_clear_scratch_table();
        moby_save_scratch_table();
        for (i = 0; i < 4; i++) {
            if ((moby = scene->mobys[i]) != 0) {
            moby_pack_render_fields(moby, 0x404040, 14, 0, 0);
            moby_count++;
            moby->flags |= 1;
            } else {
                break;
            }
        }
        moby_draw_list((s32)moby_array, -1, 1);
        for (i = 0; i < 4; i++) {
            if ((moby = scene->mobys[i]) != 0) {
            moby->flags &= 0xFFFE;
            } else {
                break;
            }
        }
        mem_copy_quadword_pairs(&saved_camera_matrix, &camera_position_l00.matrix, 64);
        saved_zoom = view_projection_state_l00.zoom;
        saved_camera_position = camera_position_l00.pos;
        moby_preview_target_prepare(8, 8, 0, 1.0f);
        func_0013C478(&view_matrix);
        matrix_rotate_x(&view_matrix, &view_matrix, scene->rotation_x);
        matrix_rotate_y(&view_matrix, &view_matrix, scene->rotation_y);
        matrix_rotate_z(&view_matrix, &view_matrix, scene->rotation_z);
        mem_copy_quadword_pairs(&camera_position_l00.matrix, &view_matrix, 64);
        camera_position_l00.pos = scene->pos;
        camera_build_view_matrices();
        preview_light_vectors[0] = preview_light_color.vector;
        preview_light_vectors[2] = preview_second_light_color.vector;
        preview_light_vectors[1] = preview_light_direction.vector;
        preview_light_vectors[3] = preview_second_light_direction.vector;
        if (moby_count == 1) {
            s32 a = D_002224AC;
            s32 b = D_002224A8;
            moby_draw_list((s32)scene->mobys[0], 1, 0);
            D_002224AC = a;
            D_002224A8 = b;
        } else {
            s32 a, b;
            batch_next = moby_batch;
            for (i = 0; i < 4; i++) {
                moby = scene->mobys[i];
                if (moby) {
                    mem_copy_quadword_pairs(batch_next, moby, sizeof(Object));
                    batch_next++;
                }
            }
            a = D_002224AC;
            b = D_002224A8;
            moby_draw_list((s32)moby_batch, moby_count, 0);
            D_002224AC = a;
            D_002224A8 = b;
        }
        gfx_put_draw_env_level();
        view_projection_state_l00.zoom = saved_zoom;
        view_setup_projection();
        mem_copy_quadword_pairs(&camera_position_l00.matrix, &saved_camera_matrix, 64);
        camera_position_l00.pos = saved_camera_position;
        camera_build_view_matrices();
        gs_add_register_write(0x42, 0x8000000044ULL, 0);
        gs_add_register_write(8, 5, 0);
        func_L00_00679408();
        moby_restore_scratch_table();
        moby_draw_finish();
        if (scripted_scene_l00.scene->quad_count != 0) {
            s32 base = 0;
            s32 n;
            s32 j;

            gs_state_cache_begin(screen_effects_gs_state_cache_l00);
            for (n = 0; n < scripted_scene_l00.scene->quad_count; n++) {
                gs_set_tex0_cached(&quad_draw_context, offscreen_target_tex0_l00);
                if (scene->f31) {
                    u32 c;

                    gs_set_blend_mode(&quad_draw_context, 1, 2, 1);
                    c = scene_screen_get_tint(scene);
                    quad_draw_context.color[0] = c;
                    quad_draw_context.color[1] = c;
                    quad_draw_context.color[2] = c;
                    quad_draw_context.color[3] = c;
                } else {
                    gs_set_blend_mode(&quad_draw_context, 2, 2, 1);
                    quad_draw_context.color[0] = 0x80808080;
                    quad_draw_context.color[1] = 0x80808080;
                    quad_draw_context.color[2] = 0x80808080;
                    quad_draw_context.color[3] = 0x80808080;
                }
                for (j = 0; j < 4; j++) {
                    quad_draw_context.st[j].u = scene->su * quad_corner_x_offsets_l00[j] + 0.5f;
                    quad_draw_context.st[j].v = scene->sv * quad_corner_y_offsets_l00[j] + 0.5f;
                    quad_draw_context.pos[j] = scene->vertices[base + j];
                }
                draw_buffers_submit_quad(&quad_draw_context, 1);
                if (scene->f32_) {
                    scene_screen_draw_glint(scene, &scene->vertices[base], offscreen_target_tex0_l00);
                }
                base += 4;
            }
            if (scene->f30) {
                texture_uploads_frame_begin(1);
                base = 0;
                for (n = 0; n < scripted_scene_l00.scene->quad_count; n++) {
                    for (j = 0; j < 4; j++) {
                        quad_draw_context.pos[j] = scene->vertices[base + j];
                    }
                    scene_screen_draw_flash(scene);
                    base += 4;
                }
                dma_close_draw_section();
            }
            gs_state_cache_end(screen_effects_gs_state_cache_l00);
        }
    } else {
        moby_draw_all();
    }
    func_L00_00599920();
}
