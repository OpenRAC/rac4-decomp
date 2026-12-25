/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_registration.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct Type1 Type1;
struct Type1 {
    s32 f0;
    char _p4[0xC];
    s32 f10;
    char _p14[0x8C];
    s32 fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x64];
    char f120[0x64];
    s32 f184;
    s32 f188;
    NetworkRegistry *registry;
    s32 f190;
};

extern void func_01EF382C(void *, s32, s32);
extern void func_01EFDE94(u8 *arg0);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern char *libc_strcpy(char *, char *);
extern s32 func_01EF30EC(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern s32 xml_node_has_children(void *arg0);
extern s32 xml_node_first_child(void *arg0);
extern s32 xml_node_value(void *arg0);
extern void func_01F06988(s8 *arg0);
extern s32 xml_node_parent(s32 *arg0);
extern void checkbox_input_tag_join_form(NetworkRegistrantB8 *, s32 *, void **);
extern u8 D_001707C8[];
extern char D_0019D980[];
extern char D_0019D990__pal[];
extern char D_0019D9A0[];
extern u8 D_0019D9B0[];
extern char D_0019D938[];
extern u8 D_0019D9D0[];
extern char D_0019D9D8__pal[];
extern char D_19D9E8[];
extern char D_0019D9F0[];

/* Builds a checkbox tag from a node: base setup and defaults, its attributes and label, then
   joins its form. */
void checkbox_input_tag_init(void *object, s32 node, s32 forms, s32 arg3) {
    Type1 *arg0 = object;
    char *value;

    func_01EF382C(arg0, node, arg3);
    arg0->fB0 = D_001707C8;
    func_01EFDE94((u8 *)arg0);
    ui_read_int_attribute(arg0->f0, (s32)D_0019D980, &arg0->fB4);
    func_01EF328C(arg0->f0, (s32)D_0019D990__pal, &arg0->f184);
    func_01EF328C(arg0->f0, (s32)D_0019D9A0, &arg0->f188);
    value = (char *)xml_node_attribute((void *)arg0->f0, D_0019D9B0);
    if (value != NULL) {
        libc_strcpy(arg0->f120, value);
    } else {
        assert_fail(D_0019D938, 0x48);
    }
    if (xml_node_attribute((void *)arg0->f0, D_0019D9D0) != 0) {
        arg0->fB8 = 1;
    }
    if (func_01EF30EC(arg0->f0, (s32)D_0019D9D8__pal, &arg0->f10) == 0) {
        arg0->f10 = 1;
    }
    func_01EF339C(arg0->f0, D_19D9E8, &arg0->fA0);
    if (xml_node_has_children((void *)arg0->f0) != 0) {
        libc_strcpy(arg0->fBC, (char *)xml_node_value((void *)xml_node_first_child((void *)arg0->f0)));
    }
    if (func_01EF30EC(arg0->f0, (s32)D_0019D9F0, &arg0->f190) == 0) {
        arg0->f190 = 0;
    }
    if (arg0->fBC == NULL) {
        assert_fail(D_0019D938, 0x69);
    }
    func_01F06988((s8 *)arg0->fBC);
    checkbox_input_tag_join_form((NetworkRegistrantB8 *)arg0, (s32 *)xml_node_parent((s32 *)arg0->f0), (void **)forms);
}
