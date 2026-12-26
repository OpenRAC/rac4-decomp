/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern s32 libc_strcmp(const char *, const char *);
extern void web_page_take_finished_download(void *, void *);
typedef struct { char _p0[0x54]; void (*f54)(void *, s32, s32, s32, s32); } VTab;
typedef struct { VTab *vt; } Obj;
extern Obj *web_get_renderer(void);
extern void *ui_widget_get_name(void *);
extern void image_tag_set_image(void *arg0, s32 arg1, s32 arg2);
extern void web_request_construct(char *arg0);
extern void web_request_destruct(void *arg0, s32 arg1);
extern u16 web_request_get_image_width(void *arg0);
extern u16 web_request_get_image_height(void *arg0);
extern s32 web_request_get_tag_id(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 str_image_tag_module_cpp[];
extern char str_image_tag[];

/* Completion callback of an image download: finds the image tag with the request's id, hands it
   the data, checks for status 200 and notifies an object from `web_get_renderer` of the id, data and
   size. */
void image_tag_on_download_complete(s32 status, s32 data, s32 size, void *arg3)
{
    u8 request[0x270];
    s32 s0;
    s32 temp;
    s32 s2;
    s32 i;
    Obj *s1;
    void **p;

    if (data == 0) {
        assert_fail((char *)str_image_tag_module_cpp, 0x6A);
    }
    s2 = 0;
    web_request_construct((char *)request);
    web_page_take_finished_download(arg3, request);
    p = (void **)(*(s32 *)((char *)arg3 + 0x6358) + 8);
    for (i = 0; i < 0x100; i++) {
        s2 = *(s32 *)p;
        p = (void **)((char *)p + 4);
        if (libc_strcmp((char *)ui_widget_get_name((void *)s2), str_image_tag) != 0)
            continue;
        temp = *(s32 *)((char *)s2 + 0x140);
        if (temp == web_request_get_tag_id(request))
            break;
    }
    if (s2 == 0) {
        assert_fail((char *)str_image_tag_module_cpp, 0x7D);
    }
    image_tag_set_image((void *)s2, data, size);
    if (status != 0xC8) {
        assert_fail((char *)str_image_tag_module_cpp, 0x87);
    }
    s1 = web_get_renderer();
    s0 = web_request_get_tag_id(request);
    s2 = web_request_get_image_width(request);
    i = web_request_get_image_height(request);
    s1->vt->f54(s1, s0, data, s2, i);
    web_request_destruct(request, 2);
}
