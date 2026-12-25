/* cflags: -G16 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"
#include "names/level_00.h"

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
    vu0_q *verts;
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

extern Holder D_L00_0023BE00;
extern Object *moby_array;
extern s32 D_002224AC, D_002224A8;
extern Camera camera_position_l00;
extern Display D_L00_0023C640;
extern vu0_q D_L00_00245400[];
extern Quad quad_draw_context;
extern u8 D_L00_0023E940[];
Vector D_L00_0021E460 = {{0x3F333333, 0x3F333333, 0x3F333333, 0xBEB33333}};
Vector D_L00_0021E470 = {{0, 0, 0, 0}};
Vector D_L00_0021E480 = {{0xBF13B646, 0xBF13B646, 0xBF13B646, 0}};
Vector D_L00_0021E490 = {{0, 0, 0, 0}};
f32 D_L00_0021E440[4] = {-0.5f, -0.5f, 0.5f, 0.5f};
f32 D_L00_0021E450[4] = {0.5f, -0.5f, 0.5f, -0.5f};
u64 D_L00_0021DA58 = 0x25256925ULL;

extern void func_L00_00599918(void);
extern void func_L00_00599920(void);
extern void moby_draw_begin(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_pack_render_fields(Object *, u32, u64, u64, u64);
extern void func_0046D2A0(s32, s32, s32);
extern void func_004537D0(void *, const void *, s32);
extern void func_L00_005AD5F0(s32, s32, s32, f32);
extern void func_0013C478(Matrix *);
extern void func_0013C5C0(Matrix *, Matrix *, f32);
extern void func_0013C668(Matrix *, Matrix *, f32);
extern void func_0013C518(Matrix *, Matrix *, f32);
extern void camera_build_view_matrices(void);
extern void func_L00_005AD688(void);
extern void func_00447BA8(void);
extern void func_004E7990(s32, u64, s32);
extern void func_L00_00679408(void);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void gs_state_cache_begin(void *);
extern void gs_state_cache_end(void *);
extern void func_0044D668(Quad *, u64);
extern void gs_set_blend_mode(Quad *, s32, s32, s32);
extern u32 func_L00_005AD6A8(PreviewScene *);
extern void draw_buffers_submit_quad(Quad *, s32);
extern void func_L00_005AD9B8(PreviewScene *, vu0_q *, u64);
extern void func_00448C68(s32);
extern void func_L00_005AD7E8(PreviewScene *);
extern void func_00448D98(void);
extern void func_0046D3A0(void);

/* Draws up to four mobys of the current preview scene with the scene's own camera and fixed
   lighting, restores the game camera, then draws the scene's textured quads; a single moby is
   drawn directly, several are copied into a temporary batch. */
void func_L00_005ADE50(void)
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
    scene = D_L00_0023BE00.scene;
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
        func_0046D2A0((s32)moby_array, -1, 1);
        for (i = 0; i < 4; i++) {
            if ((moby = scene->mobys[i]) != 0) {
            moby->flags &= 0xFFFE;
            } else {
                break;
            }
        }
        func_004537D0(&saved_camera_matrix, &camera_position_l00.matrix, 64);
        saved_zoom = D_L00_0023C640.zoom;
        saved_camera_position = camera_position_l00.pos;
        func_L00_005AD5F0(8, 8, 0, 1.0f);
        func_0013C478(&view_matrix);
        func_0013C5C0(&view_matrix, &view_matrix, scene->rotation_x);
        func_0013C668(&view_matrix, &view_matrix, scene->rotation_y);
        func_0013C518(&view_matrix, &view_matrix, scene->rotation_z);
        func_004537D0(&camera_position_l00.matrix, &view_matrix, 64);
        camera_position_l00.pos = scene->pos;
        camera_build_view_matrices();
        D_L00_00245400[0] = D_L00_0021E460.vector;
        D_L00_00245400[2] = D_L00_0021E470.vector;
        D_L00_00245400[1] = D_L00_0021E480.vector;
        D_L00_00245400[3] = D_L00_0021E490.vector;
        if (moby_count == 1) {
            s32 a = D_002224AC;
            s32 b = D_002224A8;
            func_0046D2A0((s32)scene->mobys[0], 1, 0);
            D_002224AC = a;
            D_002224A8 = b;
        } else {
            s32 a, b;
            batch_next = moby_batch;
            for (i = 0; i < 4; i++) {
                moby = scene->mobys[i];
                if (moby) {
                    func_004537D0(batch_next, moby, sizeof(Object));
                    batch_next++;
                }
            }
            a = D_002224AC;
            b = D_002224A8;
            func_0046D2A0((s32)moby_batch, moby_count, 0);
            D_002224AC = a;
            D_002224A8 = b;
        }
        func_L00_005AD688();
        D_L00_0023C640.zoom = saved_zoom;
        func_00447BA8();
        func_004537D0(&camera_position_l00.matrix, &saved_camera_matrix, 64);
        camera_position_l00.pos = saved_camera_position;
        camera_build_view_matrices();
        func_004E7990(0x42, 0x8000000044ULL, 0);
        func_004E7990(8, 5, 0);
        func_L00_00679408();
        moby_restore_scratch_table();
        moby_draw_finish();
        if (D_L00_0023BE00.scene->quad_count != 0) {
            s32 base = 0;
            s32 n;
            s32 j;

            gs_state_cache_begin(D_L00_0023E940);
            for (n = 0; n < D_L00_0023BE00.scene->quad_count; n++) {
                func_0044D668(&quad_draw_context, D_L00_0021DA58);
                if (scene->f31) {
                    u32 c;

                    gs_set_blend_mode(&quad_draw_context, 1, 2, 1);
                    c = func_L00_005AD6A8(scene);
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
                    quad_draw_context.st[j].u = scene->su * D_L00_0021E440[j] + 0.5f;
                    quad_draw_context.st[j].v = scene->sv * D_L00_0021E450[j] + 0.5f;
                    quad_draw_context.pos[j] = scene->verts[base + j];
                }
                draw_buffers_submit_quad(&quad_draw_context, 1);
                if (scene->f32_) {
                    func_L00_005AD9B8(scene, &scene->verts[base], D_L00_0021DA58);
                }
                base += 4;
            }
            if (scene->f30) {
                func_00448C68(1);
                base = 0;
                for (n = 0; n < D_L00_0023BE00.scene->quad_count; n++) {
                    for (j = 0; j < 4; j++) {
                        quad_draw_context.pos[j] = scene->verts[base + j];
                    }
                    func_L00_005AD7E8(scene);
                    base += 4;
                }
                func_00448D98();
            }
            gs_state_cache_end(D_L00_0023E940);
        }
    } else {
        func_0046D3A0();
    }
    func_L00_00599920();
}
