/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    u8 f0[0x48];
    void (*get_size)(void *, f32 *, f32 *);
} Type1;

typedef struct {
    u8 f0[0xD8];
    Type1 *vtable;
} Type2;

extern char str_navigation_cpp[];
extern void assert_fail(const char *, s32);

/* Sets one coordinate outside the selected edge of the object's bounds. */
void ui_focus_set_wrap_point(s32 edge, f32 *x, f32 *y, s32 arg3, s32 arg4, Type2 *object) {
    f32 size[2];

    object->vtable->get_size(object, &size[0], &size[1]);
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
            assert_fail(str_navigation_cpp, 0x27B);
            break;
    }
}
