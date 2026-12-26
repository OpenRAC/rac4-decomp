/* cflags:  */
#include "names/levels.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct { char pad0[0x30]; s128 value; float x; char pad1[0x1c]; float y; char pad2[0x70]; float a; float b; } LimitedViewRecord;
extern float func_0055D828(float, float);
extern void camera_scripted_set_position(int, s128);
extern void camera_scripted_set_angles(int, void *);
/* Passes two numbers of the record through func_0055D828 with their two other values, then sends
   the record's quadword and a vector of the results to `camera_scripted_set_position` and `camera_scripted_set_angles`
   for slot `slot`. */
void camera_scripted_set_limited_view(LimitedViewRecord *p, int slot) {
    float v[4];
    v[0] = 0.0f;
    v[1] = p->y;
    v[2] = p->x;
    v[3] = 0.0f;
    v[1] = func_0055D828(v[1], p->a);
    v[2] = func_0055D828(v[2], p->b);
    camera_scripted_set_position(slot, p->value);
    camera_scripted_set_angles(slot, v);
}
