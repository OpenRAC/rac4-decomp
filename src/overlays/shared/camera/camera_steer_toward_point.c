/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/levels.h"

typedef struct CameraFollowData {
    u8 pad0[0x60];
    vu0_q look_point;
} CameraFollowData;

typedef struct Camera {
    u8 pad0[0x70];
    CameraFollowData *follow_data;
} Camera;

extern void camera_steer_stick_to_direction(Camera *obj, vu0_q *offset, f32 arg2);

// Calls `camera_steer_stick_to_direction` with point minus obj->f70->f60 (x, y and z; w is point's).
void camera_steer_toward_point(Camera *obj, vu0_q *point, f32 arg2)
{
    vu0_q offset;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(offset) : "0"(*point), "j"(obj->follow_data->look_point));
    camera_steer_stick_to_direction(obj, &offset, arg2);
}
