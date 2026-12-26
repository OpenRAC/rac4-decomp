/* cflags:  -Wuninitialized -Wa,-G0 */
#include "pal/decomp.h"
#include "names/pal/level_08.h"
#include "names/pal/levels.h"
typedef int solver_s128 __attribute__((mode(TI)));
typedef unsigned int solver_u128 __attribute__((mode(TI)));
typedef solver_s128 s128; typedef solver_u128 u128;

s64 path_compute_segment_lengths(s32 arg0, s32 arg1);
float path_get_length_by_id(s32 arg0, float a, float b, s32 arg1, float c);
int D_L08_00222714 = 0;
extern u32 level_splines[];
void platform_chain_init_path_l08(void *arg0) {
    s32 temp_4;
    s32 var_2;
    void *temp_17;

    temp_17 = M2C_FIELD(arg0, void **, 0xAC);
    path_compute_segment_lengths(M2C_FIELD(temp_17, s32 *, 0x14), 0U);
    M2C_FIELD(arg0, s128 *, 0x10) = (s128) M2C_FIELD(level_splines[M2C_FIELD(temp_17, s32 *, 0x14)], s128 *, 0x10);
    M2C_FIELD(temp_17, s32 *, 0x24) = (s32) (((path_get_length_by_id(M2C_FIELD(temp_17, s32 *, 0x14), 0.0f, 0.0f, 1, 100000.0f) * 2.4f * 5.0f) + 2.0f) / 6.0f);
    temp_4 = M2C_FIELD(temp_17, s32 *, 8);
    if (temp_4 != -1) {
        var_2 = D_L08_00222714 + ((u32) temp_4 << 8);
    } else {
        var_2 = 0;
    }
    M2C_FIELD(temp_17, s32 *, 0x1C) = var_2;
}
