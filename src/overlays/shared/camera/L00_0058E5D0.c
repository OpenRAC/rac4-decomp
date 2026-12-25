/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "vu0.h"
#include "names/levels.h"

typedef struct Type2 {
    u8 pad0[0x60];
    vu0_q f60;
} Type2;

typedef struct Type1 {
    u8 pad0[0x70];
    Type2 *f70;
} Type1;

extern void camera_steer_stick_to_direction(Type1 *obj, vu0_q *offset, f32 arg2);

// Calls `camera_steer_stick_to_direction` with point minus obj->f70->f60 (x, y and z; w is point's).
void func_L00_0058E5D0(Type1 *obj, vu0_q *point, f32 arg2)
{
    vu0_q offset;
    __asm__("vsub.xyz %0, %1, %2" : "=j"(offset) : "0"(*point), "j"(obj->f70->f60));
    camera_steer_stick_to_direction(obj, &offset, arg2);
}
