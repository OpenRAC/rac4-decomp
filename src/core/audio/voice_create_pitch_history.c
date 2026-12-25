/* cflags: -fno-opt-stack */
#include "common.h"

#include "common.h"
#include "names/core.h"

typedef struct Type1 {
    f32 f0;
    s32 f4;
    void *f8;
} Type1;

void func_001480F8(void *, s32, s32);

extern s32 *(*D_0016F740_[])(s32, s32);

/* Allocates the pitch history record and its history buffer, clears them and sets the period to
   1000. Returns 1 on failure. */
s32 voice_create_pitch_history(Type1 **out) {
    Type1 *history;
    void *buffer;

    if (out == 0) {
        return 1;
    }
    *out = 0;
    history = (Type1 *)D_0016F740_[0](1, 0xC);
    if (history == 0) {
        return 1;
    }
    *out = history;
    buffer = D_0016F740_[0](0xD, 4);
    history->f8 = buffer;
    if (buffer == 0) {
        return 1;
    }
    history->f4 = 0;
    history->f0 = 1000.0f;
    func_001480F8(buffer, 0, 0x34);
    return 0;
}
