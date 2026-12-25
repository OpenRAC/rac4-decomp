#include "common.h"
#include "names/game.h"

typedef struct {
    u8 pad[0x98];
    s32 f98;
    u8 tail[0x1C];
} Type1;

extern void copy_aligned(void *, const void *, s32);
extern s32 int_wrap_range(void *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s32 gui_context_current(void);

extern s32 D_20C690[][3];
extern s32 D_222010;
extern Type1 D_308108[];

/* Copies and shuffles the current context's 3-entry table and marks the opposite context's flag bit 0. */
void func_004A80F0(s32 count, s32 seed) {
    s32 values[3];
    s32 index = gui_context_current();
    s32 *p = D_20C690[index];
    s32 i;

    copy_aligned(values, p, count * 4);
    for (i = 0; i < count; i++) {
        p[i] = values[int_wrap_range(&D_222010, i + seed, 0, count - 1)];
    }
    D_308108[index == 0 ? 1 : 0].f98 |= 1;
}
