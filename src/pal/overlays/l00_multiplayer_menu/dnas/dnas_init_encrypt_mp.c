/* cflags: @ee296 @eeas -O2 -G0 */
/* C adapted from OpenRAC/rac3-decomp func_L39_004D0DA8. */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct { s32 w[2]; } S8;

typedef struct {
    s32 a;
    s32 b;
    s32 c;
    s32 d;
    s32 e;
    s32 f;
} CipherParams;

extern S8 dnas_context_label_name_mp[];
extern s32 dnas_identifier_mask_mp_l00[];
extern s32 D_L00_00530BA0[];
extern s32 crypto_obj_new_pal(s32 *);
extern s32 crypto_obj_apply_getter_ntsc(s32, void *, s32);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, CipherParams *);
extern s32 alg_load_encrypt_key_checked_mp_menu_ntsc(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

u8 *dnas_mix_identifier_mp_menu_2(u8 *arg0, u8 *arg1);

s32 dnas_init_encrypt_mp(s32 arg0, void *arg1, s32 arg2, s32 arg3, s32 *arg4, void *arg5, s32 *arg6) {
    S8 key = dnas_context_label_name_mp[0];
    CipherParams info;
    s32 h = 0;
    s32 ctx = 0;
    s32 ret;

    while ((ret = crypto_obj_new_pal(&h)) == 0 && (ret = crypto_obj_apply_getter_ntsc(h, arg5, arg0)) == 0
           && (ret = crypto_handle_new(&ctx)) == 0) {
        info.a = arg2;
        info.b = 0;
        info.c = arg3;
        info.d = (s32)arg4;
        info.e = (s32)dnas_mix_identifier_mp_menu_2((u8 *)dnas_identifier_mask_mp_l00, (u8 *)&key);
        info.f = 0;
        ret = crypto_handle_generate_and_set(ctx, D_L00_00530BA0, &info);
        if (ret == 0) {
            ret = alg_load_encrypt_key_checked_mp_menu_ntsc(ctx, h, arg1, 0);
        }
        break;
    }
    crypto_obj_free(&h);
    *arg6 = ctx;
    return ret;
}
