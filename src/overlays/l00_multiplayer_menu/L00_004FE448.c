/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004C2648). */
typedef struct Type2 {
    u8 pad0[0x94];
    u8 *rbuf_buf;
    s32 rbuf_len;
    u8 pad9C[0x10];
    u8 *wbuf_buf;
    s32 wbuf_len;
    u8 padB4[4];
    s32 fB8;
    s32 fBC;
    u8 padC0[8];
    void *fC8;
    u8 padCC[0x2C];
    void *fF8;
    void *fFC;
    u8 pad100[0x14];
    s32 f114;
    s32 f118;
    s32 f11C;
    s32 f120;
    u8 pad124[0x198 - 0x124];
} Type2;

typedef struct Type3 {
    s32 version;
    u8 pad4[0x48];
    s32 f4C;
    u8 pad50[4];
    Type2 *s3;
} Type3;

extern void func_L00_004FAD28(void *);
extern void func_L00_004FE578(void *);
extern void func_L00_00500C68(void *);
extern void *func_0011A518(void *, s32, s32);

void func_L00_004FE448(Type3 *s) {
    u8 *rp = s->s3->rbuf_buf;
    u8 *wp = s->s3->wbuf_buf;
    s32 rlen = s->s3->rbuf_len;
    s32 wlen = s->s3->wbuf_len;
    void *a = s->s3->fF8;
    void *b = s->s3->fFC;

    if (s->s3->fC8 != 0) {
        func_L00_004FAD28(s->s3->fC8);
        s->s3->fC8 = 0;
    }
    func_L00_004FE578(s);
    func_0011A518(s->s3, 0, sizeof(Type2));
    s->s3->rbuf_len = rlen;
    s->s3->wbuf_len = wlen;
    s->s3->rbuf_buf = rp;
    s->s3->wbuf_buf = wp;
    s->s3->fF8 = a;
    s->s3->fFC = b;
    if (s->s3->rbuf_buf != 0) {
        func_0011A518(s->s3->rbuf_buf, 0, s->s3->rbuf_len);
    }
    func_L00_00500C68(s);
    s->f4C = 0;
    s->s3->f114 = 0;
    s->s3->f118 = 0;
    s->s3->f11C = 0;
    s->s3->f120 = 0;
    s->version = 0x300;
    s->s3->fB8 = 0;
    s->s3->fBC = 0;
}
