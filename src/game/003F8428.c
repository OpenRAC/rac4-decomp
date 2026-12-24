/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { void *p; void *q; s32 w; } Iv;
typedef struct { s32 a; s32 b; } Pair;
typedef struct { s32 p; s32 n; } Param;
typedef struct { u8 *label; s32 *bits; u8 *salt; Param *param; u8 *seed; s32 flags; } Info;

extern u8 D_003CF490[];
extern u8 D_003CF498[];
extern u8 D_003CF4A0[];
extern Iv D_003CF4A8;
extern u8 D_003CB8A0[];
extern u8 *func_003F81A0(u8 *, u8 *);
extern s32 func_003FF720(s32 *);
extern void func_003FFB10(void);
extern s32 func_003FF7F0(s32, void *, Pair *);
extern s32 func_003FD478(s32 *);
extern void func_003FCEC0(void);
extern s32 func_003FD588(s32, void *, Info *);
extern s32 func_003FF4F8(s32, s32, void *, s32);
extern s32 func_003FF588(s32, s32, s32 *, s32, s32, s32, s32, s32);
extern s32 func_003FF668(s32, s32, s32 *, s32, s32, s32);
extern void func_003FF788(s32 *);
extern void func_003FD538(s32 *);

/* Sets up a cipher context from the key data and decrypts the block with it. */
s32 func_003F8428(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    u8 name[8];
    u8 salt[8];
    u8 seed[8];
    Iv iv;
    Pair key;
    Param param;
    Info info;
    s32 bits;
    s32 used;
    s32 extra;
    s32 handle;
    s32 ctx;
    s32 ret;

    __builtin_memcpy(name, D_003CF490, 8);
    __builtin_memcpy(salt, D_003CF498, 8);
    __builtin_memcpy(seed, D_003CF4A0, 8);
    iv = D_003CF4A8;
    handle = 0;
    ctx = 0;
    while ((ret = func_003FF720(&handle)) == 0) {
        key.b = a5;
        key.a = a1;
        if ((ret = func_003FF7F0(handle, (void *)func_003FFB10, &key)) != 0) {
            break;
        }
        if ((ret = func_003FD478(&ctx)) != 0) {
            break;
        }
        param.p = a3;
        bits = 0x14;
        param.n = 0x10;
        info.label = func_003F81A0(D_003CB8A0, name);
        info.bits = &bits;
        info.salt = func_003F81A0(D_003CB8A0, salt);
        info.param = &param;
        info.seed = func_003F81A0(D_003CB8A0, seed);
        info.flags = 0;
        ret = func_003FD588(ctx, (void *)func_003FCEC0, &info);
        if (ret == 0) {
            ret = func_003FF4F8(ctx, handle, &iv, 0);
            if (ret == 0) {
                ret = func_003FF588(ctx, a2, &used, a4 * 16, a0, a4 * 16, 0, 0);
                if (ret == 0) {
                    ret = func_003FF668(ctx, a2 + used, &extra, a4 * 16 - used, 0, 0);
                }
            }
        }
        break;
    }
    func_003FF788(&handle);
    func_003FD538(&ctx);
    return ret;
}
