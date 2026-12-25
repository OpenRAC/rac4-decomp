/* cflags: -ffast-math -Wuninitialized */
#include "common.h"
#include "names/levels.h"

/* The smaller of two numbers. */
static __inline__ float min_f32(float a, float b) { return a > b ? b : a; }
/* The larger of two numbers. */
static __inline__ float max_f32(float a, float b) { return a < b ? b : a; }

/* Clear the first word and clamp the next two float components. */
void rig_joint_angles_clamp(long a1, long a2, float *limits, unsigned int angles_address)
{
    float z;

    *(u32 *)angles_address = 0;
    z = *(float *)(angles_address + 8);
    *(float *)(angles_address + 4) = max_f32(min_f32(*(float *)(angles_address + 4), limits[3]), limits[2]);
    *(float *)(angles_address + 8) = max_f32(min_f32(z, limits[5]), limits[4]);
}
