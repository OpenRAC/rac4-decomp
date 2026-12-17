#include "common.h"
s32 func_0014D0E0__pal(f32 x) {
    s32 r;
    if (x > 96.0f) {
        r = 261;
        goto end;
    }
    if (x > 88.0f) {
        r = 241;
        goto end;
    }
    if (x > 80.0f) {
        r = 221;
        goto end;
    }
    if (x > 72.0f) {
        r = 201;
        goto end;
    }
    if (x > 64.0f) {
        r = 181;
        goto end;
    }
    if (x > 56.0f) {
    low:
        return 161;
    }
    if (x > 48.0f)
        goto low;
    if (x > 40.0f)
        return 161;
    r = 161;
end:
    return r;
}
