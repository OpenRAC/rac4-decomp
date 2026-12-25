/* cflags: */
/* C from the PAL source src/pal/game/camera/camera_update_view_matrix.c (same code), renamed to the US addresses retail uses. */
#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct {
    f32 x, y, z, w;
} Row;

typedef struct {
    Row r[3];
} Mat3;

typedef struct {
    u128 q0;
    u128 q10;
    u8 pad20[0x370];
    Mat3 m;
    Mat3 inv;
    u128 pos;
    u8 pad400[0x38];
    f32 fov;
    u8 pad43C[0xD];
    u8 mode;
    u8 pad44A[0x26];
} Cam;

typedef struct {
    u128 q0;
    u128 q10;
    Mat3 m;
} CamOut;

extern s32 D_00172174[];
extern Cam cameras[];
extern CamOut camera_position;
extern f32 D_002372F0[];
extern f32 math_sin(f32);
extern f32 math_cos(f32);
extern void func_004537D0(void *dst, void *src, s32 size);

/* Builds a player's view matrix and position from the camera axes and publishes them to the
   global view; in split screen it also sets the projection tangent. */
void camera_update_view_matrix(s32 player)
{
    Cam *camera;
    u128 position;

    if (D_00172174[0] >= 2) {
        Cam *a = &cameras[player];

        if (a->mode == 1) {
            f32 h = a->fov * 0.5f;
            D_002372F0[0] = math_sin(h) / math_cos(h);
        } else {
            D_002372F0[0] = 0.62f;
        }
    }
    camera = &cameras[player];
    camera->inv.r[0].x = -camera->m.r[1].x;
    camera->inv.r[1].x = -camera->m.r[1].y;
    camera->inv.r[2].x = -camera->m.r[1].z;
    camera->inv.r[0].y = -camera->m.r[2].x;
    camera->inv.r[1].y = -camera->m.r[2].y;
    camera->inv.r[2].y = -camera->m.r[2].z;
    position = camera->q0;
    camera->inv.r[0].z = camera->m.r[0].x;
    camera->inv.r[1].z = camera->m.r[0].y;
    camera->inv.r[2].z = camera->m.r[0].z;
    camera->pos = position;
    camera_position.q0 = position;
    camera_position.q10 = cameras[player].q10;
    func_004537D0(&camera_position.m, &cameras[player].m, 0x30);
}
