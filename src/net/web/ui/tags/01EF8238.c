/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern s32 libc_strcmp(const char *, const char *);
extern void func_01EE60F8(void *, void *);
typedef struct { char _p0[0x54]; void (*f54)(void *, s32, s32, s32, s32); } VTab;
typedef struct { VTab *vt; } Obj;
extern Obj *func_01EEE1FC(void);
extern void *func_01EF3E04(void *);
extern void image_tag_set_image(void *arg0, s32 arg1, s32 arg2);
extern void func_01F075F4(char *arg0);
extern void func_01F0760C(void *arg0, s32 arg1);
extern u16 func_01F07688(void *arg0);
extern u16 func_01F07690(void *arg0);
extern s32 func_01F076A4(void *arg0);
extern void assert_fail(char *arg0, s32 arg1);
extern u8 D_0019D070[];
extern char D_0019D0D0[];

/* Completion callback of an image download: finds the image tag with the request's id, hands it
   the data, checks for status 200 and notifies an object from func_01EEE1FC of the id, data and
   size. */
void func_01EF8238(s32 status, s32 data, s32 size, void *arg3)
{
    u8 request[0x270];
    s32 s0;
    s32 temp;
    s32 s2;
    s32 i;
    Obj *s1;
    void **p;

    if (data == 0) {
        assert_fail((char *)D_0019D070, 0x6A);
    }
    s2 = 0;
    func_01F075F4((char *)request);
    func_01EE60F8(arg3, request);
    p = (void **)(*(s32 *)((char *)arg3 + 0x6358) + 8);
    for (i = 0; i < 0x100; i++) {
        s2 = *(s32 *)p;
        p = (void **)((char *)p + 4);
        if (libc_strcmp((char *)func_01EF3E04((void *)s2), D_0019D0D0) != 0)
            continue;
        temp = *(s32 *)((char *)s2 + 0x140);
        if (temp == func_01F076A4(request))
            break;
    }
    if (s2 == 0) {
        assert_fail((char *)D_0019D070, 0x7D);
    }
    image_tag_set_image((void *)s2, data, size);
    if (status != 0xC8) {
        assert_fail((char *)D_0019D070, 0x87);
    }
    s1 = func_01EEE1FC();
    s0 = func_01F076A4(request);
    s2 = func_01F07688(request);
    i = func_01F07690(request);
    s1->vt->f54(s1, s0, data, s2, i);
    func_01F0760C(request, 2);
}
