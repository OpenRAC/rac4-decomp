/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(void *, const u8 *);
extern s32 libc_strlen(u8 *);
extern s32 libc_strncmp(char *, char *, s32);
extern s32 xml_node_parent(s32 *arg0);
extern s32 xml_node_attribute(void *arg0, const u8 *arg1);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF30EC(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF328C(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01EFC598(void *arg0, s32 arg1, s32 arg2);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 D_0019D490[];
extern s32 D_0019D4A0[];
extern s32 D_0019D4B8[];
extern s32 D_0019D4C8[];
extern s32 D_0019D4D8[];
extern s32 D_0019D4E8[];
extern s32 D_0019D500[];
extern s32 D_0019D518[];
extern s32 D_0019D530[];
extern s32 D_0019D540[];
extern s32 D_0019D548[];
extern s32 D_0019D550[];
extern s32 D_0019D560[];
extern s32 D_0019D568[];
extern s32 D_0019D578[];
extern s32 D_0019D580[];
extern s32 D_0019D590[];
extern s32 D_0019D5A0[];
extern s32 D_0019D5A8[];
extern s32 D_0019D5B8[];
extern s32 D_0019D5D0[];
extern s32 D_0019D5E8[];

/* Reads a text input tag's attributes (length, colors, size, value, flags such as optional,
   readonly and editable) and then joins its form. */
void text_input_tag_parse(s32 *tag, s32 node, s32 forms) {
    u8 buf[16];
    s32 sp10 = (s32)buf;
    s32 *p;
    s32 temp_v0_2;
    s32 temp_v0_3;

    p = tag + 182;
    ((void (*)(void))((s32 *)tag[44])[29])();
    ui_read_int_attribute(tag[0], (s32)D_0019D490, p);
    if (*p >= 0x201) {
        assert_fail((char *)D_0019D4A0, 0x5C);
    }
    if (*p <= 0) {
        assert_fail((char *)D_0019D4A0, 0x60);
        *p = 0;
    }
    func_01EF328C(tag[0], (s32)D_0019D4B8, tag + 12);
    func_01EF328C(tag[0], (s32)D_0019D4C8, tag + 11);
    func_01EF328C(tag[0], (s32)D_0019D4D8, tag + 319);
    func_01EF328C(tag[0], (s32)D_0019D4E8, tag + 320);
    func_01EF328C(tag[0], (s32)D_0019D500, tag + 321);
    func_01EF328C(tag[0], (s32)D_0019D518, tag + 322);
    ui_read_int_attribute(tag[0], (s32)D_0019D530, tag + 177);
    func_01EF339C(tag[0], D_0019D540, tag + 40);
    p = (s32 *)xml_node_attribute((void *)tag[0], (const u8 *)D_0019D548);
    if (p != 0) {
        func_01EFC598(tag, (s32)p, libc_strlen((u8 *)p));
    }
    p = D_0019D550;
    if (xml_node_attribute((void *)tag[0], (const u8 *)p) != 0) {
        func_01EF339C(tag[0], p, &sp10);
        if (libc_strncmp((char *)sp10, (char *)D_0019D560, 4) == 0) {
            tag[5] = 1;
        }
    }
    temp_v0_2 = xml_node_attribute((void *)tag[0], (const u8 *)D_0019D568);
    if (temp_v0_2 != 0) {
        if (libc_strcmp((void *)temp_v0_2, (const u8 *)D_0019D578) == 0) {
            tag[317] = 1;
        } else {
            tag[317] = 0;
        }
    }
    p = (s32 *)xml_node_attribute((void *)node, (const u8 *)D_0019D580);
    temp_v0_3 = xml_node_attribute((void *)node, (const u8 *)D_0019D590);
    if (p != 0) {
        if (temp_v0_3 != 0) {
            assert_fail((char *)D_0019D4A0, 0x9E);
        }
        if (libc_strcmp((void *)p, (const u8 *)D_0019D5A0) == 0) {
            tag[174] = 1;
            tag[4] = 1;
        } else {
            tag[174] = 0;
        }
    } else if (temp_v0_3 != 0) {
        if (libc_strcmp((void *)temp_v0_3, (const u8 *)D_0019D578) == 0) {
            tag[174] = 1;
            tag[4] = 1;
        } else {
            tag[174] = 0;
        }
    }
    func_01EF30EC(tag[0], (s32)D_0019D5A8, tag + 4);
    p = tag + 323;
    func_01EF30EC(tag[0], (s32)D_0019D5B8, tag + 38);
    if (func_01EF30EC(tag[0], (s32)D_0019D5D0, p) == 0) {
        *p = 0;
    }
    p = tag + 324;
    if (func_01EF30EC(tag[0], (s32)D_0019D5E8, p) == 0) {
        *p = 0;
    }
    ((void (*)(void *, s32, s32))((s32 *)tag[44])[30])(tag, xml_node_parent((s32 *)tag[0]), forms);
}
