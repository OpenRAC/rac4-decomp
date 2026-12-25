#include "common.h"
#include "names/core.h"
/* Returns the analysis window length, 161 to 261 samples in steps of 20, for period x. */
s32 voice_window_length(f32 period) {
    s32 r;
    if (period > 96.0f) {
        r = 261;
        goto end;
    }
    if (period > 88.0f) {
        r = 241;
        goto end;
    }
    if (period > 80.0f) {
        r = 221;
        goto end;
    }
    if (period > 72.0f) {
        r = 201;
        goto end;
    }
    if (period > 64.0f) {
        r = 181;
        goto end;
    }
    if (period > 56.0f) {
    low:
        return 161;
    }
    if (period > 48.0f)
        goto low;
    if (period > 40.0f)
        return 161;
    r = 161;
end:
    return r;
}
