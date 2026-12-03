/* cflags: @ee296 -O2 -G0 */
#include "common.h"

/* Copies a 0x60-byte hash context by struct assignment and runs the keyed hash rounds for record types 3 and 4; other types assert. */
typedef struct {
    u64 w[12];
} Ctx60;

extern void func_0011EAA0(char *file, s32 line, char *expr);
extern void func_01EAE980(void *);
extern void *func_01EAEA48(void *, const void *, s32);
extern void func_01EAEBE0(u8 *ctx, u8 *out, u32 len);
extern void func_01EB1C20(s32 *arg0);
extern void *func_01EB1C60(void *, const void *, s32);
extern void func_01EB1DC0(void *, void *);
extern u8 D_0019A488[];
extern u8 D_0019A490[];
extern u8 D_0019A498[];
extern u8 D_0019A4A0[];
extern char D_0019A4A8[];
extern char D_0019A4F8[];

void func_01EE10F0(u8 *arg0)
{
    Ctx60 base;
    Ctx60 work;
    Ctx60 hc;
    u8 dig[0x14];
    u8 tmp[10];
    Ctx60 *w;
    Ctx60 *w4;

    if ((u32)(*(s32 *)(arg0 + 4) - 3) < 2) {
        func_01EB1C20((s32 *)&base);
        func_01EB1C60(&base, arg0 + 0xE0, 0x30);
        work = base;
        w = &work;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A488, 1);
        func_01EAEA48(&hc, arg0 + 0xE0, 0x30);
        func_01EAEA48(&hc, arg0 + 0x90, 0x20);
        func_01EAEA48(&hc, arg0 + 0x70, 0x20);
        func_01EAEBE0((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w, dig, 0x14);
        func_01EB1DC0(arg0 + 0x110, w);
        *w = base;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A490, 2);
        func_01EAEA48(&hc, arg0 + 0xE0, 0x30);
        func_01EAEA48(&hc, arg0 + 0x90, 0x20);
        func_01EAEA48(&hc, arg0 + 0x70, 0x20);
        func_01EAEBE0((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w, dig, 0x14);
        func_01EB1DC0(arg0 + 0x120, w);
        *w = base;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A498, 3);
        func_01EAEA48(&hc, arg0 + 0xE0, 0x30);
        func_01EAEA48(&hc, arg0 + 0x90, 0x20);
        func_01EAEA48(&hc, arg0 + 0x70, 0x20);
        func_01EAEBE0((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w, dig, 0x14);
    }

    if (*(s32 *)(arg0 + 4) == 4) {
        w4 = &work;
        func_01EB1DC0(arg0 + 0x130, w4);
        *w4 = base;
        func_01EAE980(&hc);
        func_01EAEA48(&hc, D_0019A4A0, 4);
        func_01EAEA48(&hc, arg0 + 0xE0, 0x30);
        func_01EAEA48(&hc, arg0 + 0x90, 0x20);
        func_01EAEA48(&hc, arg0 + 0x70, 0x20);
        func_01EAEBE0((u8 *)&hc, dig, 0x14);
        func_01EB1C60(w4, dig, 0x14);
        func_01EB1DC0(arg0 + 0x140, w4);
    } else if (*(s32 *)(arg0 + 4) == 3) {
        func_01EB1DC0(tmp, &work);
        func_01EB1C20((s32 *)&work);
        func_01EB1C60(&work, tmp, 5);
        func_01EB1C60(&work, arg0 + 0x70, 0x20);
        func_01EB1C60(&work, arg0 + 0x90, 0x20);
        func_01EB1DC0(arg0 + 0x130, &work);
        func_01EB1C20((s32 *)&work);
        func_01EB1C60(&work, tmp + 5, 5);
        func_01EB1C60(&work, arg0 + 0x90, 0x20);
        func_01EB1C60(&work, arg0 + 0x70, 0x20);
        func_01EB1DC0(arg0 + 0x140, &work);
    } else {
        func_0011EAA0(D_0019A4A8, 0x130, D_0019A4F8);
    }
}
