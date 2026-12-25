/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

typedef struct {
    u8 f0[0x48];
    void (*f48)(void *, f32 *, f32 *);
} Type1;

typedef struct {
    u8 f0[0xD8];
    Type1 *fD8;
} Type2;

extern char D_0019C8A0[];
extern void assert_fail(const char *, s32);

/* Sets one coordinate outside the selected edge of the object's bounds. */
void func_01EF4CF4(s32 edge, f32 *x, f32 *y, s32 arg3, s32 arg4, Type2 *object) {
    f32 size[2];

    object->fD8->f48(object, &size[0], &size[1]);
    switch (edge) {
        case 0:
            *y = size[1] + 1000.0f;
            break;
        case 1:
            *y = -1000.0f;
            break;
        case 3:
            *x = -1000.0f;
            break;
        case 2:
            *x = size[0] + 1000.0f;
            break;
        default:
            assert_fail(D_0019C8A0, 0x27B);
            break;
    }
}
