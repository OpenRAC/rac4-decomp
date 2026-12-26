/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern void web_page_queue_download(s32 a, void *b, s32 *out);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 ui_read_string_attribute(s32 a, void *b, void *out);
extern void web_request_construct(char *arg0);
extern void web_request_destruct(void *arg0, s32 arg1);
extern s32 web_request_set_url(s32 a0, s32 a1);
extern void web_request_set_callback(u8 *a0, s32 a1);
extern void web_request_set_image_size(u8 *a0, u16 a1, u16 a2);
extern void web_request_set_tag_id(void *arg0, s32 arg1);
extern void image_tag_on_download_complete();
extern s32 image_module_id_attribute_name[];
extern s32 str_width_2[];
extern s32 str_height_2[];
extern s32 str_src[];
extern s32 image_module_empty_name[];
extern s32 str_download[];
extern s32 str_pre[];

/* Reads id, size and src from the node and, if src is not empty, requests the image with that
   URL; writes the request handle and 1 (when the download attribute is "pre") or 2 to the last
   argument. */
void image_tag_module_request_download(s32 arg0, s32 node, s32 arg2, void *browser, s32 *out_request) {
    s32 sp[6];
    s32 request[154];
    s32 var_v0;
    s32 t;

    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    sp[3] = 0;
    web_request_construct(request);
    libc_memset(request, 0, 0x268);
    ui_read_int_attribute(node, image_module_id_attribute_name, &sp[4]);
    ui_read_int_attribute(node, str_width_2, &sp[2]);
    ui_read_int_attribute(node, str_height_2, &sp[3]);
    ui_read_string_attribute(node, str_src, &sp[1]);
    if (libc_strcmp((void *)sp[1], image_module_empty_name) != 0) {
        ui_read_string_attribute(node, str_download, &sp[0]);
        web_request_set_image_size(request, sp[2], sp[3]);
        web_request_set_url(request, sp[1]);
        web_request_set_callback(request, image_tag_on_download_complete);
        web_request_set_tag_id(request, sp[4]);
        web_page_queue_download(*(s32 *)((u8 *)browser + 0x14), request, &sp[5]);
        var_v0 = libc_strcmp(str_pre, sp[0]);
        t = sp[5];
        if (var_v0 == 0) {
            out_request[1] = t;
            out_request[0] = 1;
        } else {
            out_request[1] = t;
            out_request[0] = 2;
        }
    }
    web_request_destruct(request, 2);
}
