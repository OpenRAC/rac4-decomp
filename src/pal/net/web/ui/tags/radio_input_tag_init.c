/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Type1 {
    void *f0;
    u8 _p4[0xC];
    s32 f10;
    u8 _p14[0x8C];
    s32 fA0;
    u8 _pA4[0xC];
    u8 *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x64];
    char f120[0x64];
    s32 f184;
    s32 f188;
    s32 f18C;
    s32 f190;
    s32 f194;
} Type1;

extern void func_01EF382C(void *, s32, s32);
extern void func_01EFD674(u8 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern char *libc_strcpy(char *, char *);
extern void assert_fail(char *, s32);
extern s32 func_01EF30EC(s32, s32, s32 *);
extern s32 xml_node_has_children(void *);
extern s32 xml_node_first_child(void *);
extern s32 xml_node_value(void *);
extern void func_01F06988(s8 *);
extern s32 xml_node_parent(s32 *);
extern void radio_input_tag_join_form();
extern u8 D_001707B8[];
extern u8 D_0019D898[];
extern u8 D_0019D8A8[];
extern u8 D_0019D838[];
extern u8 D_0019D8C8[];
extern u8 D_0019D8D0__pal[];
extern char D_0019D858[];
extern u8 D_0019D8F0[];
extern u8 D_0019D8F8[];
extern u8 D_0019D908[];
extern u8 D_0019D920[];

/* Builds a radio input tag from a node: base setup and defaults, its attributes and label, then
   joins its form. */
void radio_input_tag_init(Type1 *tag, s32 node, s32 forms, s32 arg3) {
    s32 value;
    s32 *p;

    func_01EF382C(tag, node, arg3);
    tag->fB0 = D_001707B8;
    func_01EFD674((u8 *)tag);
    ui_read_int_attribute((s32)tag->f0, (s32)D_0019D898, &tag->fB4);
    func_01EF328C((s32)tag->f0, (s32)D_0019D8A8, &tag->f184);
    func_01EF328C((s32)tag->f0, (s32)D_0019D838, &tag->f188);
    func_01EF339C((s32)tag->f0, D_0019D8C8, &tag->fA0);
    value = xml_node_attribute(tag->f0, D_0019D8D0__pal);
    if (value != 0) {
        libc_strcpy(tag->f120, (char *)value);
    } else {
        assert_fail(D_0019D858, 0x45);
    }
    if (xml_node_attribute(tag->f0, D_0019D8F0) != 0) {
        tag->fB8 = 1;
    }
    p = &tag->f10;
    if (func_01EF30EC((s32)tag->f0, (s32)D_0019D8F8, p) == 0) {
        *p = 1;
    }
    if (xml_node_has_children(tag->f0) != 0) {
        libc_strcpy(tag->fBC, (char *)xml_node_value((void *)xml_node_first_child(tag->f0)));
    }
    if (tag->fBC == 0) {
        assert_fail(D_0019D858, 0x5A);
    }
    func_01F06988((s8 *)tag->fBC);
    p = &tag->f190;
    if (func_01EF30EC((s32)tag->f0, (s32)D_0019D908, p) == 0) {
        *p = 0;
    }
    p = &tag->f194;
    if (func_01EF30EC((s32)tag->f0, (s32)D_0019D920, p) == 0) {
        *p = 0;
    }
    radio_input_tag_join_form(tag, xml_node_parent(tag->f0), forms);
}
