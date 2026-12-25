/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"
/* Ported from rac3-decomp's func_L39_004E3B68 (src/levels/39_multiplayer_menu/L39_004E3B68.c, GPL-3.0), the same code in both games. */

typedef struct N_004E3B68 {
    s32 f[8];
} N_004E3B68;
typedef struct V_004E3B68 {
    s32 _p0[3];
    s32 (*fC)(s32, s32 *, s32, s32, s32, s32);
} V_004E3B68;
typedef struct K_004E3B68 {
    s32 f0;
    s32 f4[21];
    V_004E3B68 *f58;
} K_004E3B68;
typedef struct Type1 {
    s32 _p0[2];
    K_004E3B68 *f8;
} Type1;
extern void bn_init(N_004E3B68 *);
extern void bn_free(N_004E3B68 *);
extern s32 bn_num_bits(s32 *);
extern void bn_bin2bn(s32, u32, N_004E3B68 *);
extern s32 func_L00_0051F6F0(N_004E3B68 *, N_004E3B68 *, K_004E3B68 *);
extern s32 func_L00_005386D0(N_004E3B68 *, s32);
/* RSA mode 2: private-decrypts the input, then has the method's padding hook decode it into out.
   Returns 0 on success, 2 for a wrong command or 3 if the input is longer than the modulus. */
s32 rsa_method_private_decrypt(Type1 *ctx, s32 command, s32 out, u32 *out_len, u32 capacity, s32 input, u32 input_len, s32 options) {
    N_004E3B68 a;
    N_004E3B68 b;
    u32 size;
    K_004E3B68 *key;
    s32 ret;
    s32 r;
    ret = 1;
    if (command != 2) {
        return 2;
    }
    bn_init(&a);
    bn_init(&b);
    key = ctx->f8;
    size = (bn_num_bits(key->f4) + 7) / 8;
    if (capacity >= size) {
        if (size < input_len) {
            ret = 3;
        } else {
            bn_bin2bn(input, input_len, &a);
            if (func_L00_0051F6F0(&b, &a, key) == 0) {
                r = func_L00_005386D0(&b, out);
                if (key->f58->fC(out, (s32 *)&size, out, r, size, options) == 0) {
                    ret = 0;
                    *out_len = size;
                }
            }
        }
    }
    bn_free(&b);
    bn_free(&a);
    return ret;
}
