/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strlen(u8 *);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern void *web_copy_string(void *, const void *, s32);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01EF382C(void *);
extern void func_01EF8CB4(u8 *p);
extern void func_01F06988(s8 *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 D_001704B0[];
extern u8 D_0019D1C8[];
extern u8 D_0019D1D0[];
extern u8 D_0019D1D8[];
extern u8 D_0019D1E0[];
extern u8 D_0019D1E8[];
extern u8 D_0019D1F0[];
extern u8 D_0019D1F8[];
extern char D_0019D208[];

typedef struct { u8 b[0x80]; } B80;
typedef struct {
    s32 f0;
    u8 pad4[0xC];
    s32 f10;
    u8 pad14[0x9C];
    u8 *fB0;
    B80 blk;
    u8 pad134[0x28];
    s32 f15C;
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
} R;

/* Builds a static image tag from a node: reads index, width, height, x, y, href and imageName; a
   non-empty href makes it selectable. */
void static_image_tag_init(R *tag, s32 node)
{
    s32 index;
    B80 *href;
    s32 image_name;

    func_01EF382C(tag);
    tag->fB0 = D_001704B0;
    func_01EF8CB4((u8 *)tag);
    ui_read_int_attribute(node, (s32)D_0019D1C8, &index);
    ui_read_int_attribute(node, (s32)D_0019D1D0, &tag->f15C);
    ui_read_int_attribute(node, (s32)D_0019D1D8, &tag->f160);
    ui_read_int_attribute(node, (s32)D_0019D1E0, &tag->f164);
    ui_read_int_attribute(node, (s32)D_0019D1E8, &tag->f168);
    func_01EF339C(node, D_0019D1F0, &href);
    image_name = xml_node_attribute((void *)tag->f0, D_0019D1F8);
    if (image_name == 0) {
        assert_fail(D_0019D208, 0x3D);
    }
    web_copy_string((u8 *)tag + 0x134, (void *)image_name, 0x20);
    tag->blk = *href;
    if (libc_strlen((u8 *)tag + 0x134) == 0) {
        assert_fail(D_0019D208, 0x41);
    }
    tag->f16C = index;
    if (&tag->blk != 0 && libc_strlen((u8 *)&tag->blk) != 0) {
        tag->f10 = 1;
        func_01F06988((s8 *)&tag->blk);
        return;
    }
    tag->f10 = 0;
}
