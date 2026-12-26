/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"
#include "names/pal/resident_data.h"

typedef struct Type1 Type1;
typedef struct { char _p0[0x48]; void (*f48)(Type1 *, s32); } Type2;
struct Type1 {
    s32 f0; s32 f4; s32 f8; s32 fC; s32 f10; s32 f14; s32 f18; s32 f1C;
    s32 f20; s32 f24; s32 f28; s32 f2C; s32 f30; s32 f34;
    char f38[0x40];
    s32 f78; s32 f7C; s32 f80;
    s32 f84[4];
    s32 f94; s32 f98; s32 f9C;
    void *fA0; s32 fA4; s32 fA8; s32 fAC;
    Type2 *fB0;
};
extern void *libc_memset(void *, s32, u32);
extern void ui_focus_links_clear(void *);
extern char str_tag_class_not_set[];

// Resets the object: clears its buffer and state words, then calls the reset hook of its table.
void ui_widget_reset(Type1 *p) {
    libc_memset(p->f38, 0, 0x40);
    p->f0 = 0;
    p->f4 = 0;
    p->f8 = 0;
    p->f18 = 0;
    p->f1C = 0;
    p->f20 = 0;
    p->f24 = 0;
    p->f28 = 0;
    p->f94 = 0;
    p->f34 = 0;
    p->f78 = 0;
    p->f7C = 0;
    p->fC = 0;
    p->f14 = 0;
    p->f10 = 1;
    p->f30 = 0xFFFF0000;
    p->fA0 = str_tag_class_not_set;
    p->fB0->f48(p, 1);
    ui_focus_links_clear(p->f84);
    p->f98 = 0;
    p->f9C = 0;
    p->fA8 = 0;
}
