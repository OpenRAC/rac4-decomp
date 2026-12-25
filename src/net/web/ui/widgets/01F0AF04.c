/* cflags: @ee296 @eeas -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct Stream Stream;
typedef struct Sink Sink;
typedef struct {
    u8 pad0[0x5C];
    void (*f5C)(Sink *, s32, s32, s32, f32, f32, f32, f32, s32, s32, f32);
    void (*f60)(Sink *, s32, s32, s32, s32, s32, s32, s32, s32);
} SinkCalls;
struct Sink { SinkCalls *f0; };
typedef struct { u8 pad0[0x60]; s32 (*f60)(Stream *); u8 pad64[0x10]; s32 (*f74)(Stream *); } StreamCalls;
struct Stream {
    s32 f0, f4, f8;
    u8 padC[0xC];
    f32 f18, f1C, f20, f24, f28;
    s32 f2C, f30, f34;
    u8 pad38[0x48];
    Sink **f80;
    u8 pad84[0x1C];
    s32 fA0;
    u8 padA4[0xC];
    StreamCalls *fB0;
    s32 fB4, fB8, fBC;
    s32 *fC0;
    s32 fC4, fC8, fCC;
    u8 padD0[0x10];
    s32 *fE0;
};

extern char ui_list_box_file_name[];
extern void assert_fail(char *, s32);

static inline s32 first(Stream *s) { return s->fB0->f60(s); }
static inline s32 current(Stream *s) { return s->fB0->f74(s); }

/* Draws the list box: first the box with its scroll share, then each visible row, flagging the
   selected one. */
void func_01F0AF04(Stream *list)
{
    Sink *renderer = *list->f80;
    s32 a;
    s32 b;
    f32 scroll_share;
    s32 count;
    s32 i;

    if (renderer == NULL) {
        assert_fail(ui_list_box_file_name, 0xB0);
    }
    a = list->f2C;
    b = list->f30;
    if (list->f8 != 0) {
        a = list->fB8;
        b = list->fB4;
    }
    scroll_share = 0.0f;
    if (list->fCC > 0) {
        f32 done = current(list) + 1.0f;
        f32 most = list->fC4;
        f32 have = list->fCC;
        most = most <= have ? most : have;
        scroll_share = done / most;
    }
    renderer->f0->f5C(renderer, list->f4, a, b, list->f18, list->f1C, list->f24, list->f28, list->fC8, list->fA0, scroll_share);
    if (list->fCC > 0) {
        count = list->fC8 < list->fCC ? list->fC8 : list->fCC;
        for (i = 0; i < count; i++) {
            s32 last = i + first(list) == current(list);

            renderer->f0->f60(renderer, list->fE0[i + first(list)], list->f34, list->fC0[i + first(list)], i, last, list->f2C, list->f30, list->fA0);
        }
    }
}
