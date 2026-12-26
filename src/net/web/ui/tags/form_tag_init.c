/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    char s[0x20];
    s16 end;
} Name;

typedef struct {
    s32 xml_node;
    u8 pad04[0xAC];
    void *table;
    u8 padB4[0x1C];
    char first[0x100];
    char second[0x100];
    s32 f2D0;
    s32 f2D4;
} FormTag;

extern void ui_widget_init(FormTag *);
extern void form_tag_set_defaults(FormTag *);
extern char *xml_node_attribute(s32, char *);
extern void libc_strcpy(char *, char *);
extern s32 libc_strcmp(char *, char *) __attribute__((pure));
extern void assert_fail(char *, s32);
extern u8 form_tag_vtable[];
extern char str_action[];
extern char str_form_tag_cpp[];
extern char str_enctype[];
extern Name str_x_www_form_urlencoded;
extern char str_method[];
extern char str_post_3[];
extern char str_get_3[];
extern char str_login[];

/* Reads a record's names and flags from its settings, reporting missing or unknown values. It is declared with a result it never sets. */
s32 form_tag_init(FormTag *obj) {
    char *v;
    char *first;
    char *second;
    char *dst;

    ui_widget_init(obj);
    obj->table = form_tag_vtable;
    form_tag_set_defaults(obj);
    first = xml_node_attribute(obj->xml_node, str_action);
    if (first != NULL) {
        libc_strcpy(obj->first, first);
    } else {
        assert_fail(str_form_tag_cpp, 0x63);
    }
    second = xml_node_attribute(obj->xml_node, str_enctype);
    dst = obj->second;
    if (second != NULL) {
        libc_strcpy(dst, second);
    } else {
        *(Name *)dst = str_x_www_form_urlencoded;
    }
    v = xml_node_attribute(obj->xml_node, str_method);
    if (v != NULL) {
        if (libc_strcmp(v, str_post_3) == 0 || libc_strcmp(v, str_get_3) == 0) {
            if (libc_strcmp(v, str_post_3) == 0) {
                obj->f2D4 = 0;
            } else {
                obj->f2D4 = 1;
            }
            obj->f2D0 = 0;
        } else if (libc_strcmp(v, str_login) == 0) {
            obj->f2D0 = 1;
        } else {
            assert_fail(str_form_tag_cpp, 0x8A);
        }
    } else {
        assert_fail(str_form_tag_cpp, 0x90);
    }
}
