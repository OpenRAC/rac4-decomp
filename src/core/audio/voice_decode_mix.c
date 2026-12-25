/* cflags: -fno-opt-stack */
#include "common.h"
#include "names/core.h"

extern s32 voice_decode_mix_checked(void *object0, void *object1, void *object2,
                         const void *plane0, const void *plane1, const void *plane2,
                         u32 unused6, u32 unused7, u32 unused8);

/* Calls voice_decode_mix_checked with three decoder handles and three channel requests. */
s32 voice_decode_mix(void *first, void *second, void *third, const void *request0, const void *request1, const void *request2)
{
    return voice_decode_mix_checked(first, second, third, request0, request1, request2,
                         0, 0, 0);
}
