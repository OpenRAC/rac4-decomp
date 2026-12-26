/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void assert_fail(const char *, s32);
extern u8 str_image_tag_cpp[];

typedef struct Drawer Drawer;
typedef struct {
    u8 pad0[0x84];
    void (*draw)(Drawer *, s32, s32, s32, s32, s32, s32, s32, f32, f32, s32);
} DrawerVt;
struct Drawer {
    DrawerVt *vt;
};

typedef struct Obj Obj;
typedef struct {
    u8 pad0[0x20];
    s32 (*check)(Obj *);
} ObjVt;
struct Obj {
    u8 pad0[0x4];
    s32 f4;
    u8 pad8[0x80 - 0x8];
    Drawer **drawer;
    u8 pad84[0xB0 - 0x84];
    ObjVt *vt;
    u8 padB4[0x154 - 0xB4];
    s32 f154;
    s32 f158;
    s32 f15C;
    s32 f160;
    u8 pad164[0x168 - 0x164];
    f32 f168;
    s32 image_id;
};

/* Draws the image tag's picture if it has one, passing whether it is highlighted. */
void image_tag_draw(Obj *tag) {
    Drawer *drawer;
    s32 highlighted;
    s32 a1, a2, a3, t0, t1, t2;
    f32 x;
    DrawerVt *vt;
    s32 alpha;

    if (tag->image_id == 0) {
        return;
    }
    drawer = *tag->drawer;
    if (drawer == NULL) {
        assert_fail(str_image_tag_cpp, 0x9F);
    }
    alpha = 0xFF;
    highlighted = tag->vt->check(tag);
    a2 = tag->image_id;
    a1 = tag->f4;
    a3 = tag->f15C;
    t0 = tag->f160;
    t1 = tag->f154;
    t2 = tag->f158;
    x = tag->f168;
    vt = drawer->vt;
    if (highlighted != 0) {
        vt->draw(drawer, a1, a2, a3, t0, t1, t2, 1, x, x, alpha);
    } else {
        vt->draw(drawer, a1, a2, a3, t0, t1, t2, 0, x, x, alpha);
    }
}
