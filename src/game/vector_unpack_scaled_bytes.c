/* cflags: -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/game.h"

extern void vector_unpack_bytes(vu0_q *out, u32 packed);

/* Center the unpacked XYZ bytes at 127.0f and scale by W / 10000. */
vu0_q vector_unpack_scaled_bytes(const u32 *packed)
{
    vu0_q raw;
    u64 xy = vu0_pair_const(0x42FE0000, 0x42FE0000);
    u64 zw = vu0_pair_const(0x42FE0000, 0);
    vu0_q bias = vu0_pack(xy, zw);
    f32 scale;

    vector_unpack_bytes(&raw, *packed);
    scale = vec_w(raw) * 0.0001f;
    raw = vu0_sub_xyz(raw, bias);
    return vu0_scale_f(raw, scale);
}
