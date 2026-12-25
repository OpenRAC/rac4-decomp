/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"

s32 assert_fail(void *, s32);
extern u8 D_0019D208[];

typedef struct Drawer Drawer;
typedef struct {
    u8 pad0[0x88];
    void (*draw)(Drawer *, s32, void *, s32, s32, s32, s32, s32, f32, f32, s32, s32);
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
    u8 padB4[0x134 - 0xB4];
    u8 f134[0x154 - 0x134];
    f32 f154;
    f32 f158;
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
};

/* Draws the static image tag by its image name, passing whether it is highlighted. */
void static_image_tag_draw(Obj *tag) {
    Drawer *drawer = *tag->drawer;
    void *image_name = tag->f134;
    s32 highlighted;
    s32 a1, a3, t0, t1, t2, t3;
    f32 x, y;
    DrawerVt *vt;
    s32 alpha;

    if (drawer == NULL) {
        assert_fail(D_0019D208, 0x87);
    }
    alpha = 0xFF;
    highlighted = tag->vt->check(tag);
    a1 = tag->f4;
    a3 = tag->f16C;
    t0 = tag->f164;
    t1 = tag->f168;
    t2 = tag->f15C;
    t3 = tag->f160;
    x = tag->f154;
    y = tag->f158;
    vt = drawer->vt;
    if (highlighted != 0) {
        vt->draw(drawer, a1, image_name, a3, t0, t1, t2, t3, x, y, 1, alpha);
    } else {
        vt->draw(drawer, a1, image_name, a3, t0, t1, t2, t3, x, y, 0, alpha);
    }
}
