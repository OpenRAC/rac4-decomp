#include "common.h"
#include "names/levels.h"
typedef struct __attribute__((packed,aligned(4))) Type1 { u64 f0; s32 f8; } Type1;
extern s32 func_L01_006B3E48(s32, s32, s32 *, s32);
extern void func_L00_006EC318(s32, void *, s32);
static inline void put(s32 handle, s32 v) { func_L00_006EC318(handle, &v, 4); }
/* Calls func_L01_006B3E48 with 0x1AFC, 0x40 and the first argument and, if it returns a message,
   writes two 12-byte vectors and two words into it. Returns the result of that call. */
s32 respawn_pickup_send_spawn(s32 source, Type1 *first_vector, Type1 *second_vector, s32 arg3, s32 arg4) {
    Type1 first;
    Type1 second;
    s32 message;
    s32 result;
    first = *first_vector;
    second = *second_vector;
    message = 0;
    result = func_L01_006B3E48(0x1AFC, 0x40, &message, source);
    if (message != 0) {
        func_L00_006EC318(message, &first, 12);
        func_L00_006EC318(message, &second, 12);
        put(message, arg3);
        put(message, arg4);
    }
    return result;
}
