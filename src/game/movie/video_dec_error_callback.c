#include "common.h"

#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/game_data.h"

extern s32 libc_printf(const char *, ...);
extern s32 video_decoder_error_format[];

// Calls `libc_printf` with a fixed global pointer and arg1's second word, then returns 1.
s32 video_dec_error_callback(s32 arg0, s32 *arg1) {
    libc_printf((const char *)video_decoder_error_format, (const char *)arg1[1]);
    return 1;
}
