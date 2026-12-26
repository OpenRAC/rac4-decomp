/* cflags: -O2 -G8 -fopt-stack -mvu0-use-vf0-vf2 */
#include "common.h"
#include "vu0.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    vu0_q corners[4];
    u8 pad40[0x40];
} Type2;

typedef struct {
    void *f0;
    Type2 *extra_matrices;
    void *f8;
    void *fC;
    u8 f10;
    u8 f11;
    u8 pad12[2];
    f32 f14;
    s32 entry_count;
} SceneScreenTextureInfo;

typedef struct {
    u8 pad0[8];
    s32 f8;
} Type3;

/* Small-data globals shared with L00_00598560.c, which holds the strong definitions. */
u8 D_0021E284 __attribute__((weak)) = 0;
s32 scene_screen_entry_count __attribute__((weak)) = 0;
Type2 *scene_screen_extra_matrices __attribute__((weak)) = 0;
extern Type3 *scene_screen_picture;
extern vu0_q scene_screen_picture_corners[4];
extern SceneScreenTextureInfo D_0022C790[];

// Stores arg1 in `scene_screen_picture`, the entry count of D_0022C790[0] in `scene_screen_entry_count` and flag in D_0021E284, copies 4
// quadwords from src to `scene_screen_picture_corners` setting each w to 1.0, then points `scene_screen_extra_matrices` at the extra matrices of
// D_0022C790[0] when it has more than one entry and flag is set, else clears it.
void scene_screen_set_picture(vu0_q *src, Type3 *arg1, s32 flag)
{
    s32 i;
    vu0_q *dst = scene_screen_picture_corners;

    scene_screen_picture = arg1;
    scene_screen_entry_count = D_0022C790[0].entry_count;
    D_0021E284 = flag;
    for (i = 0; i < 4; i++) {
        vu0_q row = *src++;
        *dst = row;
        __asm__("vmove.w %0, $vf0" : "=j"(row) : "0"(row)); /* w = 1.0 */
        *dst++ = row;
    }
    if (D_0022C790[0].entry_count >= 2 && flag != 0) {
        scene_screen_extra_matrices = D_0022C790[0].extra_matrices;
    } else {
        scene_screen_extra_matrices = 0;
    }
}
