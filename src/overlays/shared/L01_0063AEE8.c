/* cflags: @divpad */
#include "common.h"
#include "vu0.h"

typedef struct Type1 {
    u8 _p0[0x26E4];
    s32 f26E4;
    u8 _p26E8[0x2FB0 - 0x26E8];
    f32 f2FB0;
} Type1;

extern f32 func_00548478(s32, s32, s32, s32);

// Returns a value of the object's table for the given kind, eased from the second entry to the first
// over the time left of the limit.
/* The damage of a shot of this kind at the given distance: falls from the near value to the far value over the range,
 * and by a quarter more when a kind 3 shot lands more than 10 degrees off. Zero beyond the range. */
f32 func_L01_0063AEE8(Type1 *p, s32 kind, f32 limit, f32 left, f32 angle)
{
    if (limit < left || limit <= 0.0f) {
        return 0.0f;
    }
    switch (kind) {
    case 3: {
        f32 from;
        f32 to;
        f32 t;
        f32 result;

        left -= 3.0f;
        limit -= 3.0f;
        if (left < 0.0f) {
            left = 0.0f;
        }
        from = func_00548478(p->f26E4, 3, 0, (s32)p->f2FB0);
        to = func_00548478(p->f26E4, 3, 1, (s32)p->f2FB0);
        t = (limit - left) / limit;
        from -= to;
        result = to + t * t * from;
        if (fabs_asm(angle) > 0.17453292f) {
            result *= 0.75f;
        }
        return result;
    }
    case 6: {
        f32 from;
        f32 to;

        left -= 2.0f;
        limit -= 2.0f;
        if (left < 0.0f) {
            left = 0.0f;
        }
        from = func_00548478(p->f26E4, 6, 0, (s32)p->f2FB0);
        to = func_00548478(p->f26E4, 6, 1, (s32)p->f2FB0);
        return to + (limit - left) / limit * (from - to);
    }
    case 4:
    case 7: {
        f32 from;
        f32 to;

        left -= 1.0f;
        limit -= 1.0f;
        if (left < 0.0f) {
            left = 0.0f;
        }
        from = func_00548478(p->f26E4, kind, 0, (s32)p->f2FB0);
        to = func_00548478(p->f26E4, kind, 1, (s32)p->f2FB0);
        return to + (limit - left) / limit * (from - to);
    }
    default:
        return func_00548478(p->f26E4, kind, 0, (s32)p->f2FB0);
    }
}
