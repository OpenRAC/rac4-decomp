#include "common.h"
#include "names/levels.h"

typedef struct { u8 pad[0x120]; f32 x120[3]; } CameraFollowData;
typedef struct { u8 pad[0x70]; CameraFollowData *follow_data; } Camera;
void vector_approach_axes(Camera *a0, f32 *a1, f32 *a2, f32 b, f32 c, f32 d);
extern void vector_approach_axes(Camera *a0, f32 *a1, f32 *a2, f32 b, f32 c, f32 d);
extern s32 func_005BC9B8(u8 *);
extern void func_0058A6C8(u8 *, s32, void *, s32);

/* Computes the aim target for the camera and springs the follow vector toward it, with a
   stronger pull in states 1, 3, 5, 6 and 7 that depends on a timer. From rac3-decomp's func_L01_003E5700. */
void camera_aim_spring(u8 *camera, s32 a1) {
    u8 target[16];
    u8 *follow;
    u8 *point;
    f32 scale;
    f32 x;
    f32 y;
    u8 t;
    follow = *(u8 **)(camera + 0x70);
    point = follow + 0x60;
    if (func_005BC9B8(follow + 0x146) != 0) {
        point[0xE5] = point[0xE4];
    }
    scale = (f32)*(s16 *)(point + 0xE6) * *(f32 *)(point + 0xE8);
    func_0058A6C8(camera, a1, target, point[0xE4]);
    t = point[0xE4];
    if (t == 3 || t == 5 || t == 6 || t == 7 || t == 1) {
        x = scale * -0.049999997f + 0.0599999987f;
        y = scale * -0.200000003f + 0.400000006f;
    } else {
        x = 0.00999999978f;
        y = 0.200000003f;
    }
    ((void (*)(u8 *, u8 *, void *, f32, f32, f32))vector_approach_axes)(camera, point + 0xB0, target, x, y, 0.0f);
}
