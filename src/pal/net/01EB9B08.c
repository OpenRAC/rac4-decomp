/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[0x200];
    s32 (*f200)(u16, u8 *, s32, s32, s32);
    char _p204[0x14];
    s32 f218;
} Conn;

extern s32 func_01EB9D10(Conn *c, u16 src, u8 *pkt);
extern s32 func_01EBA1B0(void *c, u16 idx);
extern s32 func_01EBA0D0(void *c, u16 idx);
extern s32 func_01EBA250(void *c, u16 idx, void *pkt);
extern s32 func_01EBA388(u8 *c, s32 unused, void *pkt);
extern s32 func_01EBA2B0(u8 *c, s32 src, void *pkt);
extern s32 func_01EBA420(u8 *c, s32 src);
extern s32 func_01EBA450(u8 *c, s32 unused, void *pkt);
extern s32 func_01EBA498(void *c, s32 src, void *pkt);
extern s32 func_01EBA5D0(void *c, u16 src, void *pkt);
extern s32 func_01EBA680(u8 *c, s32 src, void *pkt);
extern int func_01EBA758(void *c, int unused, void *pkt);
extern s32 func_01EBA7C0(void *c, u16 src, u8 *pkt, s32 size);
extern s32 func_01EBC660__pal(void *c, u16 src, u8 *pkt, s32 size);
extern s32 func_01EBCC20__pal(void *c, u16 src, u8 *pkt);
extern s32 func_01EBCD70(s32 c, s32 src, void *pkt);
extern s32 func_01EBD450(u8 *c, u16 src, u8 *pkt);

/* Dispatches a received message to the handler for its type. */
s32 func_01EB9B08__pal(Conn *c, u16 src, s32 type, u8 *pkt, s32 size, s32 arg5)
{
    s32 res;

    switch (type) {
    case 0:
        res = func_01EB9D10(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 1:
        res = func_01EBA1B0(c, src);
        if (res != 0) {
            return res;
        }
        break;
    case 16:
        res = func_01EBA0D0(c, src);
        if (res != 0) {
            return res;
        }
        break;
    case 2:
        res = func_01EBA250(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 3:
        res = func_01EBA388((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 13:
        res = func_01EBA2B0((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 4:
        res = func_01EBA420((u8 *)c, src);
        if (res != 0) {
            return res;
        }
        break;
    case 5:
        res = func_01EBA450((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 6:
        res = func_01EBA498(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 7:
        res = func_01EBA5D0(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 8:
        res = func_01EBA680((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 9:
        res = func_01EBA758(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 10:
        c->f200(src, pkt + 2, size - 2, arg5, c->f218);
        return 0;
    case 11:
        res = func_01EBA7C0(c, src, pkt, size);
        if (res != 0) {
            return res;
        }
        break;
    case 14:
        res = func_01EBC660__pal(c, src, pkt, size);
        if (res != 0) {
            return res;
        }
        break;
    case 15:
        res = func_01EBCC20__pal(c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 17:
        res = func_01EBCD70((s32)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    case 18:
        res = func_01EBD450((u8 *)c, src, pkt);
        if (res != 0) {
            return res;
        }
        break;
    }
    return 0;
}
