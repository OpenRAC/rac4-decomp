/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"

typedef struct Renderer Renderer;
typedef struct { char _p0[0x1C]; void (*f1C)(Renderer *, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32); } WebDrawVtable;
struct Renderer { WebDrawVtable *vt; };
/* Calls the method at slot 0x1C with the same arguments and 1 appended. */
void func_01EEC7D4(Renderer *renderer, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8, s32 a9, s32 a10) {
    renderer->vt->f1C(renderer, a1, a2, a3, a4, a5, a6, a7, a8, a9, a10, 1);
}
