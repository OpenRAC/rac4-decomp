#include "common.h"

extern char *func_0011A9EC(char *, char *);
extern s32 func_0011AB04(u8 *);
extern char *func_0011AFC8(char *, char *, s32);
extern void func_0015B670(char *arg0);
extern s32 func_005C17B0(void *, void *, s32);
extern s32 func_0070C410(s32);
extern void func_0070C990(void *, void *);
extern int *func_L00_0070C368(int *arg0);
extern void func_L00_0070C3E0(int *arg0, int arg1);
extern s32 func_L00_0070C538(s32 *a0, s32 a1);
extern void func_L00_0070C8C0(s32 object, s32 source);
extern s32 func_L00_00764330(s32);
extern s32 func_L00_00764B80(s32);
extern u8 *func_L00_0076F548(u8 *arg0, s32 arg1);
extern u8 D_00221620[];
extern s32 D_002233A4;
extern u8 D_172160[];
extern char D_1722FC[];
extern s32 D_0021DFE8;

typedef struct { u8 b[0x1A0]; } Blk1A0;

/* Copy the chosen menu entry, queue its text and send the menu objects their updates. */
void func_L00_0075BD20(u8 *arg0) {
    u8 buf[0x470];
    char name[0x10];
    char text[0x20];
    s32 found;
    s32 len;
    s32 v;
    u8 *obj;
    u8 *p;
    u8 *o;
    u8 *s0v;

    if (arg0[0x261] != 0 || D_0021DFE8 != 0) {
        found = 0;
        func_L00_0070C368((int *)buf);
        if (D_172160[0x250] == 0) {
            arg0[0x261] = 1;
            obj = func_L00_0076F548(*(u8 **)(D_002233A4 + 0x48), *(s32 *)(D_172160 + 0x124));
            if (obj != NULL && *(s32 *)(obj + 0x18) == 0) {
                *(Blk1A0 *)(D_172160 + 0x2E0) = *(Blk1A0 *)obj;
                if (D_172160[0x250] == 0) {
                    func_0015B670((char *)(D_172160 + 0x2E0));
                }
                found = 1;
                func_0011AFC8(name, (char *)(obj + 0x134), 0x10);
                name[0xF] = 0;
                func_L00_0070C8C0((s32)buf, (s32)obj);
            }
            arg0[0x261] = 0;
        } else {
            func_0070C990(buf, D_172160 + 0x490);
            found = 1;
            func_0011AFC8(name, (char *)(D_172160 + 0x498), 0x10);
            name[0xF] = 0;
        }
        if (found != 0) {
            v = func_L00_0070C538((s32 *)buf, func_0070C410(3));
            s0v = *(u8 **)(*(u8 **)(arg0 + 0xBC) + 0x58);
            (*(void (**)(u8 *, s32))(s0v + 0xE8))(*(u8 **)(arg0 + 0xBC), func_L00_00764330(v));
            v = func_L00_0070C538((s32 *)buf, func_0070C410(5));
            *(s32 *)(arg0 + 0x264) = v;
            s0v = *(u8 **)(*(u8 **)(arg0 + 0xC0) + 0x58);
            (*(void (**)(u8 *, s32))(s0v + 0xE8))(*(u8 **)(arg0 + 0xC0), func_L00_00764B80(v));
            arg0[0x298] = (func_L00_0070C538((s32 *)buf, func_0070C410(0x3A)) == 1);
            if (arg0[0x298] != 0 && *(u8 *)(*(u8 **)(D_002233A4 + 0x3C) + 0x30) != 0) {
                arg0[0x299] = 1;
            }
            if (func_L00_0070C538((s32 *)buf, func_0070C410(0x36)) != 0) {
                arg0[0x263] = 1;
            }
            len = func_0011AB04((u8 *)name);
            p = (u8 *)name + (len - 1);
            while ((u32)name < (u32)p && *p == 0x20) {
                p--;
            }
            p[1] = 0;
            len = func_0011AB04((u8 *)name);
            func_005C17B0(text, name, len);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(*(u8 **)(arg0 + 0xB8) + 0x58) + 0xE8))(*(u8 **)(arg0 + 0xB8), (u8 *)text);
            func_0011A9EC(D_1722FC, name);
            arg0[0x262] = 1;
        } else {
            o = *(u8 **)(arg0 + 0xB8);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, D_00221620);
            o = *(u8 **)(arg0 + 0xBC);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, D_00221620);
            o = *(u8 **)(arg0 + 0xC0);
            (*(void (**)(u8 *, u8 *))(*(u8 **)(o + 0x58) + 0xE8))(o, D_00221620);
        }
        func_L00_0070C3E0((int *)buf, 2);
    }
}
