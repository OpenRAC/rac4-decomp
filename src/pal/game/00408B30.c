/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    void *f0;
    s32 f4;
} Buffer;

typedef struct {
    s32 f0;
    s32 f4;
} Pair;

typedef struct {
    s32 f0;
    void *f4;
    void *f8;
} Output;

extern Buffer D_003CD218;
extern Buffer D_003CD220;
extern char D_003CD1B0[];
extern s32 func_00408EF0__pal(Buffer *, Buffer *, Pair *, s32);
extern s32 func_00409060__pal(Buffer *, Buffer *);
extern void func_00403308(void *, s32, s32);
extern s32 func_0040D0B8__pal(char *, s32, s32, s32, s32, Output *);
extern s32 func_0040B410__pal(s32);
extern s32 func_00408D28__pal(void *, u64 *);

s32 func_00408B30__pal(void *object, s32 arg1)
{
    u64 keys[2];
    Pair pair;
    Buffer name;
    Buffer value;
    Output output;
    s32 result;

    result = func_00408EF0__pal(&name, &value, &pair, arg1);
    if (result != 0) {
        return result;
    }
    if (func_00409060__pal(&name, &D_003CD220) == 0 && func_00409060__pal(&name, &D_003CD218) == 0) {
        return 0x21E;
    }
    func_00403308(&output, 0, 0xC);
    output.f4 = &keys[0];
    output.f8 = &keys[1];
    result = func_0040B410__pal(func_0040D0B8__pal(D_003CD1B0, 0, pair.f0, pair.f4, 0, &output));
    if (result != 0) {
        return result;
    }
    return func_00408D28__pal(object, keys);
}
