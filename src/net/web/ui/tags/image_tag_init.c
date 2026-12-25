/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void func_01EF382C(void *);
extern void func_01EF83AC(u8 *p);
extern s32 func_01EF89D8(s32 arg0, s32 arg1, s32 arg2, s32 *arg3);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01F06988(s8 *arg0);
extern char image_tag_vtable[];
extern char D_0019D100[];
extern char D_0019D108[];
extern char D_0019D110[];
extern char D_0019D118[];
extern char D_0019D120[];
extern char D_0019D128[];
extern char D_0019D130[];

typedef struct {
    u8 b[0x80];
} __attribute__((packed)) Blk80;

/* Builds an image tag from a node: base setup and defaults, then reads type, id, width, height,
   x, y and href; a non-empty href makes the image selectable. */
void image_tag_init(u8 *tag, s32 node) {
    s32 id;
    s32 href;

    func_01EF382C(tag);
    *(char **)(tag + 0xB0) = image_tag_vtable;
    func_01EF83AC(tag);
    func_01EF89D8((s32)tag, *(s32 *)tag, (s32)D_0019D100, (s32 *)(tag + 0x13C));
    ui_read_int_attribute(node, (s32)D_0019D108, &id);
    ui_read_int_attribute(node, (s32)D_0019D110, (s32 *)(tag + 0x154));
    ui_read_int_attribute(node, (s32)D_0019D118, (s32 *)(tag + 0x158));
    ui_read_int_attribute(node, (s32)D_0019D120, (s32 *)(tag + 0x15C));
    ui_read_int_attribute(node, (s32)D_0019D128, (s32 *)(tag + 0x160));
    func_01EF339C(node, D_0019D130, &href);
    if (href != 0) {
        *(Blk80 *)(tag + 0xBC) = *(Blk80 *)href;
    } else {
        *(s8 *)(tag + 0xBC) = 0;
    }
    *(s32 *)(tag + 0x4) = id;
    *(s32 *)(tag + 0x140) = id;
    if (*(s8 *)(tag + 0xBC) != 0) {
        *(s32 *)(tag + 0x10) = 1;
        func_01F06988((s8 *)(tag + 0xBC));
        return;
    }
    *(s32 *)(tag + 0x10) = 0;
}
