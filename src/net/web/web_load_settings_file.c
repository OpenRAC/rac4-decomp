/* cflags: @ee296 -O2 -G0 -fno-gcse -mno-split-addresses */
#include "network_registry_cleanup.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 libc_atoi(s32 a0);
extern s32 sceOpen(const char *name, s32 flags, ...);
extern s32 sceClose(s32 fd);
extern s32 file_lseek(s32 arg0, s32 arg1, s32 arg2);
extern s32 sceRead(s32, void *, s32);
extern s32 xml_dom_parser_create(s32 *p);
extern s8 *xml_node_child_text(s32 arg0, void *arg1);
extern void xml_parser_append_text(s32 arg0, void *arg1, s32 arg2, s32 arg3);
extern void *web_copy_string(void *, const void *, s32);
extern s32 is_decimal_digit(s32 arg0);
extern void assert_fail(const char *, s32);
extern s32 web_settings_path_prefixes[];
extern s8 web_settings_path_format[];
extern s8 str_cconfig_cpp[];
extern s8 web_settings_ip_element_name[];
extern s8 str_path[];
extern s8 str_port[];

/* Loads and parses a settings file: reads a name, an address and a number into the record.
   Returns 1 on success. */
s32 web_load_settings_file(void *record, s32 index) {
    s8 contents[0x1000];
    s8 path[0x100];
    s32 root;
    s32 fd;
    s32 size;
    s32 ok;
    s32 ret;
    s32 document;
    s8 *p;

    ret = 0;
    libc_memset(contents, 0, 0x1000);
    libc_sprintf(path, web_settings_path_format, web_settings_path_prefixes[0], index);
    fd = sceOpen(path, 1);
    if (fd < 0) {
        return ret;
    }
    size = file_lseek(fd, 0, 2);
    file_lseek(fd, 0, 0);
    if (size <= 0) {
        assert_fail(str_cconfig_cpp, 0x48);
    }
    ok = size < 0x1000;
    if (!ok) {
        assert_fail(str_cconfig_cpp, 0x4B);
    }
    sceRead(fd, contents, size);
    if (!ok) {
        assert_fail(str_cconfig_cpp, 0x4F);
    }
    sceClose(fd);
    root = 0;
    document = xml_dom_parser_create(&root);
    xml_parser_append_text(document, contents, 0, 1);
    if (root == 0) {
        assert_fail(str_cconfig_cpp, 0x7E);
    }
    p = xml_node_child_text(root, web_settings_ip_element_name);
    if (p == NULL) {
        assert_fail(str_cconfig_cpp, 0x84);
    }
    web_copy_string(record, p, 0x40);
    p = xml_node_child_text(root, str_path);
    if ((s32)record == -0x44) {
        assert_fail(str_cconfig_cpp, 0x88);
    }
    web_copy_string((u8 *)record + 0x44, p, 0x100);
    p = xml_node_child_text(root, str_port);
    if (p == NULL || is_decimal_digit(p[0]) == 0) {
        assert_fail(str_cconfig_cpp, 0x8C);
    }
    *(s32 *)((u8 *)record + 0x40) = libc_atoi((s32)p);
    xml_document_free((NetworkReleaseObject *)(u32)document);
    xml_node_free((void **)root);
    ret = 1;
    *(s32 *)((u8 *)record + 0x144) = 1;
    return ret;
}
