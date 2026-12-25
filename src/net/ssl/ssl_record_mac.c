/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct { char _p0[8]; u32 f8; u32 fC; char _p10[0x10]; u32 f20; u32 f24; u32 f28; u32 f2C; } Ctx;

extern void libc_assert_fail(char *file, s32 line, char *expr);
extern void func_01EAE980(void *);
extern void *func_01EAEA48(void *, const void *, s32);
extern void rt_sha1_final(u8 *ctx, u8 *out, u32 len);
extern void rt_md5_init(s32 *arg0);
extern void *func_01EB1C60(void *, const void *, s32);
extern void rt_md5_final(u8 *out, void *ctx);
extern u8 D_00199EB0[];
extern u8 D_00199EE0[];
extern s32 D_00199F28[];
extern s32 D_0019A108[];

/* Computes the SSL 3.0 record MAC over the sequence number, type, length and data, for the write
   or read direction, advancing that sequence number. Returns the MAC size (16 or 20). */
s32 ssl_record_mac(Ctx *link, s32 is_write, u8 *out, u8 type, u8 *data, u32 length) {
    u8 msg[0xB];
    u8 *end;
    u8 hc0[0x60];
    u8 hc1[0x60];
    u8 *s1;
    u32 t2;
    u32 t3;
    u32 t4;
    u32 n;
    s32 ret;

    if (is_write != 0) {
        t3 = link->f20;
        s1 = (u8 *)link + 0x110;
        t4 = link->f8;
        t2 = link->f24;
        n = t3 + 1;
        link->f20 = n;
        if (n == 0) {
            link->f24 = t2 + 1;
        }
    } else {
        t3 = link->f28;
        s1 = (u8 *)link + 0x120;
        t4 = link->fC;
        t2 = link->f2C;
        n = t3 + 1;
        link->f28 = n;
        if (n == 0) {
            link->f2C = t2 + 1;
        }
    }
    msg[0] = t2 >> 24;
    msg[1] = t2 >> 16;
    msg[2] = t2 >> 8;
    msg[3] = t2;
    msg[4] = t3 >> 24;
    msg[5] = t3 >> 16;
    msg[6] = t3 >> 8;
    msg[7] = t3;
    msg[8] = type;
    msg[9] = length >> 8;
    msg[10] = length;
    end = &msg[11];
    switch (t4) {
    case 3:
    case 4:
        ret = 0x10;
        rt_md5_init((s32 *)hc0);
        func_01EB1C60(hc0, s1, 0x10);
        func_01EB1C60(hc0, D_00199EB0, 0x30);
        func_01EB1C60(hc0, msg, end - msg);
        func_01EB1C60(hc0, data, length);
        rt_md5_final(out, hc0);
        rt_md5_init((s32 *)hc0);
        func_01EB1C60(hc0, s1, 0x10);
        func_01EB1C60(hc0, D_00199EE0, 0x30);
        func_01EB1C60(hc0, out, 0x10);
        rt_md5_final(out, hc0);
        break;
    case 5:
        ret = 0x14;
        func_01EAE980(hc1);
        func_01EAEA48(hc1, s1, 0x10);
        func_01EAEA48(hc1, D_00199EB0, 0x28);
        func_01EAEA48(hc1, msg, end - msg);
        func_01EAEA48(hc1, data, length);
        rt_sha1_final(hc1, out, 0x14);
        func_01EAE980(hc1);
        func_01EAEA48(hc1, s1, 0x10);
        func_01EAEA48(hc1, D_00199EE0, 0x28);
        func_01EAEA48(hc1, out, 0x14);
        rt_sha1_final(hc1, out, 0x14);
        break;
    default:
        ret = 0;
        libc_assert_fail((char *)D_00199F28, 0x51A, (char *)D_0019A108);
        break;
    }
    return ret;
}
