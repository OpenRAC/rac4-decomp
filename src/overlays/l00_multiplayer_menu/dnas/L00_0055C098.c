/* cflags: @ee296 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/game.h"

typedef struct { char s[8]; } Label8_55C098;
typedef struct { char s[12]; } __attribute__((aligned(4))) Label12_55C098;
typedef struct { void *data; s32 length; } Blob_55C098;
typedef struct {
    u8 *name1;
    s32 *tagLength;
    u8 *name2;
    Blob_55C098 *iv;
    u8 *name3;
    s32 end;
} Params_55C098;

extern Label8_55C098 D_L00_004B0D30;
extern Label8_55C098 D_L00_004B0D38;
extern Label8_55C098 D_L00_004B0D40;
extern Label12_55C098 D_L00_004B0D48;
extern u8 D_L00_004A99D0[];
extern s32 D_L00_005306A0[];
extern s32 D_L00_005330C0[];
extern u8 *func_L00_0055B880(u8 *mask, u8 *identifier);
extern s32 crypto_obj_new(s32 *);
extern s32 func_003FF7F0(s32, void *, void *);
extern s32 crypto_handle_new(s32 *);
extern s32 crypto_handle_generate_and_set(s32, void *, Params_55C098 *);
extern s32 func_L00_00532AA8(s32, s32, void *, s32);
extern void crypto_obj_free(s32 *);

/* Builds an encryption context for the key with a 20-byte tag and a 16-byte vector; returns the library status and stores the context. */
s32 func_L00_0055C098(void *data, void *vector, s32 length, s32 *output) {
    Label8_55C098 first = D_L00_004B0D30;
    Label8_55C098 second = D_L00_004B0D38;
    Label8_55C098 third = D_L00_004B0D40;
    Label12_55C098 algorithm = D_L00_004B0D48;
    Blob_55C098 key;
    Blob_55C098 iv;
    Params_55C098 params;
    s32 tagLength;
    s32 key_handle = 0;
    s32 context = 0;
    s32 ret;

    while ((ret = crypto_obj_new(&key_handle)) == 0 && (key.length = length, key.data = data, ret = func_003FF7F0(key_handle, D_L00_005330C0, &key)) == 0
           && (ret = crypto_handle_new(&context)) == 0) {
        iv.data = vector;
        iv.length = 0x10;
        tagLength = 0x14;
        params.name1 = func_L00_0055B880(D_L00_004A99D0, (u8 *)&first);
        params.tagLength = &tagLength;
        params.name2 = func_L00_0055B880(D_L00_004A99D0, (u8 *)&second);
        params.iv = &iv;
        params.name3 = func_L00_0055B880(D_L00_004A99D0, (u8 *)&third);
        params.end = 0;
        ret = crypto_handle_generate_and_set(context, D_L00_005306A0, &params);
        if (ret == 0) {
            ret = func_L00_00532AA8(context, key_handle, &algorithm, 0);
        }
        break;
    }
    crypto_obj_free(&key_handle);
    *output = context;
    return ret;
}
