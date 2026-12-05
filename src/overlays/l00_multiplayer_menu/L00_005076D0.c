/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CB8D0). */

extern char D_004ACE68[];

/* OpenSSL's SSL_CTX_add_session: CRYPTO_add, CRYPTO_w_lock, lh_insert, SSL_SESSION_list_add, SSL_SESSION_free,
   SSL_CTX_ctrl (SSL_CTRL_SESS_NUMBER 0x14, SSL_CTRL_GET_SESS_CACHE_SIZE 0x2B), remove_session_lock */
typedef struct Type2 {
    u8 pad0[0x1C];
    void *x1C;
    u8 pad20[0xC];
    void *x2C;
    u8 pad30[0x3C];
    s32 x6C;
} Type2;

struct Type3;
extern s32 func_L00_004FAAF0(void *, s32, s32, char *, s32);
extern void *func_L00_004F8A38(void *, void *);
extern void func_L00_00507CE0(struct Type3 *, struct Type3 *);
extern s32 func_L00_004FFD68(Type2 *, s32, s32, void *);
extern s32 func_L00_005078A8(void *, void *);

s32 func_L00_005076D0(Type2 *ctx, u8 *c) {
    s32 ret = 0;
    void *s;

    func_L00_004FAAF0(c + 0x98, 1, 0xE, D_004ACE68, 0x119);
    func_L00_004FAAC0(9, 0xC, D_004ACE68, 0x11B);
    s = func_L00_004F8A38(ctx->x1C, c);
    if (s == 0) {
        func_L00_00507CE0((struct Type3 *)ctx, (struct Type3 *)c);
    }
    if (s != 0) {
        func_L00_00507938(s);
        ret = 0;
    } else {
        ret = 1;
        if (func_L00_004FFD68(ctx, 0x2B, 0, 0) > 0) {
            while (func_L00_004FFD68(ctx, 0x14, 0, 0) > func_L00_004FFD68(ctx, 0x2B, 0, 0)) {
                void *t = ctx->x2C;
                if (t != 0) {
                    if (!func_L00_005078A8(ctx, t)) {
                        break;
                    }
                    ctx->x6C++;
                }
            }
        }
    }
    func_L00_004FAAC0(0xA, 0xC, D_004ACE68, 0x13F);
    return ret;
}
