/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"
extern s32 str_svbrowser_cpp[];
extern s32 libc_strlen(void *);
extern void *web_copy_string(void *, const void *, s32);
extern s32 web_get_input(void);
extern void assert_fail(char *arg0, s32 arg1);

/* Copies the address, referrer and other details of a clicked element into the manager and
   passes the address to the input object. */
void web_manager_take_link(u8 *manager, u8 *element) {
    u8 *vt;
    u8 *vt2;
    u8 *vt3;
    u8 *url;
    s32 s0;
    void *tp;

    vt = *(u8 **)(element + 0xB0);
    *(s32 *)(manager + 0x24) = 1;
    *(u8 **)(manager + 0x30C0) = element;
    vt = *(u8 **)(vt + 0x50);
    url = ((u8 *(*)(u8 *))(vt))(element);
    if (url == 0)
        assert_fail((char *)str_svbrowser_cpp, 0x57E);
    vt2 = *(u8 **)(element + 0xB0);
    vt2 = *(u8 **)(vt2 + 0x58);
    s0 = ((s32 (*)(u8 *))(vt2))(element);
    web_copy_string(manager + 0xB8, url, libc_strlen(url) + 1);
    vt3 = *(u8 **)(element + 0xB0);
    vt3 = *(u8 **)(vt3 + 0x5C);
    *(void **)(manager + 0xB0) = ((void *(*)(u8 *))(vt3))(element);
    tp = ((void *(*)(u8 *))(*(u8 **)(*(u8 **)(element + 0xB0) + 0x60)))(element);
    *(s32 *)(manager + 0x30BC) = s0;
    *(void **)(manager + 0xB4) = tp;
    *(s32 *)(manager + 0x30B8) = ((s32 (*)(u8 *))(*(u8 **)(*(u8 **)(element + 0xB0) + 0x64)))(element);
    tp = web_get_input();
    ((void (*)(void *, u8 *))(*(u8 **)(*(u8 **)((u8 *)tp + 0xD8) + 0x34)))(tp, url);
}
