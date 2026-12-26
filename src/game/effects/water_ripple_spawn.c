#include "common.h"
#include "names/game.h"
extern float rand_angle(void);
extern void *ripple_ring_spawn(void *, float, float, void *, unsigned char, unsigned char);
/* Calls `ripple_ring_spawn` with the point, the two sizes x and y, the two bytes a and b and a vector
   holding a random angle in its third component. Returns its result. */
void *water_ripple_spawn(void *position, unsigned char a, unsigned char b, float x, float y)
{
    float v[4];
    v[2] = rand_angle();
    v[0] = 0.0f;
    v[1] = 0.0f;
    v[3] = 0.0f;
    return ripple_ring_spawn(position, x, y, v, a, b);
}
