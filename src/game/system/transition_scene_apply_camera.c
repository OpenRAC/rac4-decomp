#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

extern void func_0013C478(void *m);
extern void matrix_rotate_z(void *dst, void *src, f32 angle);
extern void matrix_rotate_x(void *dst, void *src, f32 angle);
extern void matrix_rotate_y(void *dst, void *src, f32 angle);
extern void view_setup_projection(void);

typedef struct {
    u8 pad0[0x78];
    s32 camera_frame;
    u8 pad7C[0x18];
    u8 *camera_keys;
} LevelLoadState;

extern u8 camera_position_short[];
extern LevelLoadState level_load_state_short;
extern f32 camera_fov_tangent_short[];

/* Copies camera position, FOV, and rotated basis vectors from the current `level_load_state_short` entry to `camera_position_short`. */
s32 transition_scene_apply_camera(void) {
    f32 mat[4][4];
    u8 *entry;
    f32 *rot;
    s32 ret;

    entry = level_load_state_short.camera_keys + (level_load_state_short.camera_frame << 5);
    rot = (f32 *)(entry + 0x10);
    ret = *(u8 *)(entry + 0xC) != 0;
    camera_fov_tangent_short[0] = rot[3];
    view_setup_projection();
    *(u128 *)camera_position_short = *(u128 *)entry;
    func_0013C478(mat);
    matrix_rotate_x(mat, mat, rot[0]);
    matrix_rotate_y(mat, mat, rot[1]);
    matrix_rotate_z(mat, mat, rot[2]);
    *(f32 *)(camera_position_short + 0x20) = -mat[2][0];
    *(f32 *)(camera_position_short + 0x30) = -mat[0][0];
    *(f32 *)(camera_position_short + 0x40) = mat[1][0];
    *(f32 *)(camera_position_short + 0x24) = -mat[2][1];
    *(f32 *)(camera_position_short + 0x34) = -mat[0][1];
    *(f32 *)(camera_position_short + 0x44) = mat[1][1];
    *(f32 *)(camera_position_short + 0x28) = -mat[2][2];
    *(f32 *)(camera_position_short + 0x38) = -mat[0][2];
    *(f32 *)(camera_position_short + 0x48) = mat[1][2];
    return ret;
}
