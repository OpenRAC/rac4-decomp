/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"
extern void *mp_session[];

typedef struct Type1 Type1;

typedef struct {
    u8 pad00[0xE8];
    s32 (*fE8)(Type1 *, const void *);
    u8 padEC[4];
    void (*fF0)(Type1 *, const void *);
} Type2;

struct Type1 {
    u8 pad00[0x58];
    Type2 *f58;
};

typedef struct {
    u8 pad00[0xB8];
    Type1 *fB8;
    u8 padBC[0x260 - 0xBC];
    u8 f260;
    u8 pad261[3];
    s32 f264;
    s32 f268;
    u8 pad26C[4];
    u8 f270;
} Type3;

typedef struct {
    u8 pad00[4];
    s32 f4;
    u8 pad08[4];
} Type4;

typedef struct {
    u8 pad00[0x2F89];
    u8 f2F89;
    u8 pad2F8A[6];
    s32 f2F90;
    s32 f2F94;
    u8 pad2F98[4];
    Type4 f2F9C[2];
} Type5;

extern s32 mp_news_request(u8 *, s32);
extern u8 *func_L00_0077CE08(u8 *);
extern s32 func_L00_005C9F50(s32);

/* Refresh the list widget after a new list becomes available. */
void func_L00_0071D120(Type3 *menu)
{
    Type5 *state = *(Type5 **)((u8 *)mp_session[0] + 0x68);
    s32 index = state->f2F94;
    Type4 *heap = NULL;

    if (index >= 0) {
        heap = &state->f2F9C[index];
    }
    if (menu->f260 != 0 && state->f2F89 == 0) {
        mp_news_request((u8 *)state, 1);
        menu->f260 = 0;
    }
    if (menu->f270 != 0) {
        u8 pending = state->f2F89;

        if (pending == 0) {
            menu->f270 = pending;
        }
    }
    if (state->f2F89 == 0) {
        s32 generation = state->f2F90;

        if (menu->f264 != generation && heap != NULL) {
            Type1 *widget;
            s32 count;

            menu->f264 = generation;
            count = heap->f4;
            menu->f268 = count;
            if (count > 64) {
                menu->f268 = 64;
            }
            widget = menu->fB8;
            widget->f58->fE8(widget, NULL);
            if (menu->f268 == 0) {
                Type2 *methods = menu->fB8->f58;
                const void *text = (const void *)func_L00_005C9F50(0x2ED7);

                methods->fE8(menu->fB8, text);
            } else {
                u8 *result = func_L00_0077CE08((u8 *)state);

                widget = menu->fB8;
                widget->f58->fF0(widget, result);
            }
            menu->f268 = 0;
        }
    }
}
