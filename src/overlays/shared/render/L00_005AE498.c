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
    Object *mobys[8];
    u8 active[8];
} PreviewScene;
typedef struct { vu0_q rows[4]; } Matrix;
typedef struct {
    vu0_q pos, pad;
    Matrix matrix;
} Camera;
typedef union { u32 word[4]; vu0_q vector; } Vector;
typedef struct { u8 pad[0xB0]; f32 zoom; } Display;

extern PreviewScene D_L00_004C4B80;
extern Object *moby_array;
extern s32 D_002224AC, D_002224A8;
extern Camera camera_position_l00;
extern Display D_L00_0023C640;
extern vu0_q D_L00_00245400[];
Vector D_L00_0021E460 = {{0x3F333333, 0x3F333333, 0x3F333333, 0xBEB33333}};
Vector D_L00_0021E470 = {{0, 0, 0, 0}};
Vector D_L00_0021E480 = {{0xBF13B646, 0xBF13B646, 0xBF13B646, 0}};
Vector D_L00_0021E490 = {{0, 0, 0, 0}};
u32 D_L00_0021E4CC = 0x404040;
s32 D_L00_0021E4D0 = 0;

extern void moby_draw_begin(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
extern void func_0046D2A0(s32, s32, s32);
extern void moby_draw_finish(void);
extern void moby_pack_render_fields(Object *, u32, u64, u64, u64);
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

/* Draws up to eight preview mobys with a temporary camera, lighting and highlight flags, then
   restores the camera and each moby's render command. */
void func_L00_005AE498(void)
{
    Object moby_batch[4];
    u64 saved_commands[8];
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
    scene = &D_L00_004C4B80;
    moby_count = 0;
    moby_draw_begin();
    moby_clear_scratch_table();
    moby_save_scratch_table();
    for (i = 0; i < 8; i++) {
        moby = scene->mobys[i];
        if (moby) {
            if (scene->active[i]) moby->flags |= 1;
            moby_count++;
        }
    }
    func_0046D2A0((s32)moby_array, -1, 1);
    for (i = 0; i < 8; i++) {
        moby = scene->mobys[i];
        if (moby) {
            if (scene->active[i]) moby->flags &= 0xFFFE;
            saved_commands[i] = moby->command;
            moby_pack_render_fields(moby, D_L00_0021E4CC, 14, 0, 0);
        }
    }
    func_004537D0(&saved_camera_matrix, &camera_position_l00.matrix, 64);
    saved_zoom = D_L00_0023C640.zoom;
    saved_camera_position = camera_position_l00.pos;
    func_L00_005AD5F0(8, 8, D_L00_0021E4D0, 1.0f);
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
        moby = scene->mobys[0];
        func_0046D2A0((s32)moby, 1, 0);
        D_002224AC = a;
        D_002224A8 = b;
    } else {
        s32 a, b;
        batch_next = moby_batch;
        for (i = 0; i < 8; i++) {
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
    for (i = 0; i < 8; i++) {
        moby = scene->mobys[i];
        if (moby) moby->command = saved_commands[i];
    }
    moby_restore_scratch_table();
    moby_draw_finish();
}
