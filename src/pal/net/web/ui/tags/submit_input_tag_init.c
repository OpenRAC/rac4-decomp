/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "network_diagnostic.h"
#include "names/pal/core.h"
#include "names/pal/net.h"

typedef struct {
    s32 f0;
    char _p4[0x28];
    s32 f2C;
    s32 f30;
    char _p34[0x6C];
    s32 fA0;
    char _pA4[0xC];
    void *fB0;
    s32 fB4;
    s32 fB8;
    char fBC[0x80];
    f32 f13C;
    char _p140[0x4];
    s32 f144;
    s32 f148;
    s32 f14C;
    s32 f150;
    void *registry;
} Type1;

extern void func_01EF382C(void *, s32, s32);
extern void submit_input_tag_set_defaults(Type1 *);
extern s32 ui_read_int_attribute(s32, s32, s32 *);
extern s32 ui_read_float_attribute(void *, const u8 *, f32 *);
extern s32 func_01EF31D0(s32, s32, s32 *);
extern s32 func_01EF328C(s32, s32, s32 *);
extern s32 func_01EF339C(s32, void *, void *);
extern s32 xml_node_attribute(void *, const u8 *);
extern s32 libc_strlen(char *);
extern char *web_copy_string(char *, char *, u32);
extern s32 xml_node_parent(s32 *);
/* The submit wrapper passes both the key and entries on to 01EFFF40. */
extern void func_01F00074__pal(Type1 *, s32, void **);
extern u8 D_00170968[];
extern char D_0019DB18[];
extern char D_0019DB30[];
extern u8 D_0019DB40[];
extern char D_0019DB50[];
extern char D_0019DB58[];
extern char D_0019DB68__pal[];
extern char D_0019DB78[];
extern char D_0019DB88[];
extern char D_0019DBA0__pal[];
extern char D_0019DBB8[];
extern char D_0019DBD0[];
extern u8 D_0019DBD8[];

/* Builds a submit button from a node: base setup and defaults, its attributes and label, then
   joins its form. */
void submit_input_tag_init(void *object, s32 node, s32 forms, s32 arg3) {
    Type1 *arg0 = object;
    char *label;

    func_01EF382C(arg0, node, arg3);
    arg0->fB0 = D_00170968;
    submit_input_tag_set_defaults(arg0);
    if (forms == 0 || node == 0) {
        assert_fail(D_0019DB18, 0x35);
    }
    ui_read_int_attribute(arg0->f0, (s32)D_0019DB30, &arg0->fB4);
    ui_read_float_attribute((void *)arg0->f0, D_0019DB40, &arg0->f13C);
    func_01EF31D0(arg0->f0, (s32)D_0019DB50, &arg0->fB8);
    func_01EF328C(arg0->f0, (s32)D_0019DB58, &arg0->f30);
    func_01EF328C(arg0->f0, (s32)D_0019DB68__pal, &arg0->f2C);
    func_01EF328C(arg0->f0, (s32)D_0019DB78, &arg0->f144);
    func_01EF328C(arg0->f0, (s32)D_0019DB88, &arg0->f148);
    func_01EF328C(arg0->f0, (s32)D_0019DBA0__pal, &arg0->f14C);
    func_01EF328C(arg0->f0, (s32)D_0019DBB8, &arg0->f150);
    func_01EF339C(arg0->f0, D_0019DBD0, &arg0->fA0);
    label = (char *)xml_node_attribute((void *)arg0->f0, D_0019DBD8);
    if (label != 0) {
        web_copy_string(arg0->fBC, label, libc_strlen(label) + 1);
    }
    func_01F00074__pal(arg0, xml_node_parent((s32 *)arg0->f0), (void **)forms);
}
