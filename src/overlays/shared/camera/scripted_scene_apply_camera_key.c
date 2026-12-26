/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf6 */
#include "common.h"
#include "vu0.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad00[0x30];
    vu0_q basis[3];
    vu0_q position;
    u8 pad70[8];
    s32 index;
    u8 pad7C[0x18];
    u8 *keys;
} Camera;

typedef struct {
    vu0_q position;
    u8 pad10[0x380];
    vu0_q rows[3];
} View;

extern Camera scripted_scene;
typedef struct {
    u8 pad00[0xB0];
    f32 field;
} Lens;

extern Lens view_projection_state;
extern View mp_players;

extern void view_setup_projection(void);
extern void func_0013C478(f32 (*)[4]);
extern void matrix_rotate_x(f32 (*)[4], f32 (*)[4], f32);
extern void matrix_rotate_y(f32 (*)[4], f32 (*)[4], f32);
extern void matrix_rotate_z(f32 (*)[4], f32 (*)[4], f32);
extern void camera_apply_shake(s32, u8 *, s32);
extern void camera_update_view_matrix(s32);

/* Sets the view from the selected camera key, turned and moved by the camera's frame; returns the key's byte at 0xC. */
s32 scripted_scene_apply_camera_key(void) {
    f32 mat[4][4];
    u8 *key = scripted_scene.keys + (scripted_scene.index << 5);
    f32 *angles = (f32 *)(key + 0x10);
    s32 result = key[0xC];
    s32 acc;
    vu0_q *frame = scripted_scene.basis;
    

    view_projection_state.field = angles[3];
    view_setup_projection();
    mp_players.position = *(vu0_q *)key;
    mp_players.position = vu0_turn_acc(mp_players.position, frame, acc);
    mp_players.position = vu0_add_xyz(mp_players.position, frame[3]);
    func_0013C478(mat);
    matrix_rotate_x(mat, mat, *(f32 *)(key + 0x10));
    matrix_rotate_y(mat, mat, angles[1]);
    matrix_rotate_z(mat, mat, angles[2]);
    *(f32 *)((u8 *)&mp_players + 0x390) = -mat[2][0];
    *(f32 *)((u8 *)&mp_players + 0x394) = -mat[2][1];
    *(f32 *)((u8 *)&mp_players + 0x398) = -mat[2][2];
    *(f32 *)((u8 *)&mp_players + 0x3A0) = -mat[0][0];
    *(f32 *)((u8 *)&mp_players + 0x3A4) = -mat[0][1];
    *(f32 *)((u8 *)&mp_players + 0x3A8) = -mat[0][2];
    *(f32 *)((u8 *)&mp_players + 0x3B0) = mat[1][0];
    *(f32 *)((u8 *)&mp_players + 0x3B4) = mat[1][1];
    *(f32 *)((u8 *)&mp_players + 0x3B8) = mat[1][2];
    {
        vu0_q *rows = mp_players.rows;
        rows[0] = vu0_turn_row(mp_players.rows[0], frame[0], frame[1], frame[2], acc);
        rows[1] = vu0_turn_row(rows[1], frame[0], frame[1], frame[2], acc);
        rows[2] = vu0_turn_row(rows[2], frame[0], frame[1], frame[2], acc);
    }
    camera_apply_shake(0, (u8 *)&mp_players + 0x20, 0);
    camera_apply_shake(0, (u8 *)&mp_players + 0x30, 1);
    camera_apply_shake(0, (u8 *)&mp_players + 0x40, 2);
    camera_update_view_matrix(0);
    view_projection_state.field = angles[3];
    return result;
}
