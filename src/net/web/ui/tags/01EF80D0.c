/* cflags: @ee296 -O2 -G0 -falign-jumps=1 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strcmp(void *, const u8 *);
extern void func_01EE5FB8(s32 a, void *b, s32 *out);
extern s32 ui_read_int_attribute(s32 arg0, s32 arg1, s32 *arg2);
extern s32 func_01EF339C(s32 a, void *b, void *out);
extern void func_01F075F4(char *arg0);
extern void func_01F0760C(void *arg0, s32 arg1);
extern s32 func_01F07648(s32 a0, s32 a1);
extern void func_01F0766C(u8 *a0, s32 a1);
extern void func_01F07698(u8 *a0, u16 a1, u16 a2);
extern void func_01F076AC(void *arg0, s32 arg1);
extern void func_01EF8238();
extern s32 D_0019D090[];
extern s32 D_0019D098[];
extern s32 D_0019D0A0[];
extern s32 D_0019D0A8[];
extern s32 D_0019D0B0[];
extern s32 D_0019D0B8[];
extern s32 D_0019D0C8[];

/* Reads id, size and src from the node and, if src is not empty, requests the image with that
   URL; writes the request handle and 1 (when the download attribute is "pre") or 2 to the last
   argument. */
void func_01EF80D0(s32 arg0, s32 node, s32 arg2, void *browser, s32 *out_request) {
    s32 sp[6];
    s32 request[154];
    s32 var_v0;
    s32 t;

    sp[0] = 0;
    sp[1] = 0;
    sp[2] = 0;
    sp[3] = 0;
    func_01F075F4(request);
    libc_memset(request, 0, 0x268);
    ui_read_int_attribute(node, D_0019D090, &sp[4]);
    ui_read_int_attribute(node, D_0019D098, &sp[2]);
    ui_read_int_attribute(node, D_0019D0A0, &sp[3]);
    func_01EF339C(node, D_0019D0A8, &sp[1]);
    if (libc_strcmp((void *)sp[1], D_0019D0B0) != 0) {
        func_01EF339C(node, D_0019D0B8, &sp[0]);
        func_01F07698(request, sp[2], sp[3]);
        func_01F07648(request, sp[1]);
        func_01F0766C(request, func_01EF8238);
        func_01F076AC(request, sp[4]);
        func_01EE5FB8(*(s32 *)((u8 *)browser + 0x14), request, &sp[5]);
        var_v0 = libc_strcmp(D_0019D0C8, sp[0]);
        t = sp[5];
        if (var_v0 == 0) {
            out_request[1] = t;
            out_request[0] = 1;
        } else {
            out_request[1] = t;
            out_request[0] = 2;
        }
    }
    func_01F0760C(request, 2);
}
