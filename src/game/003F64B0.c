/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern u8 *func_003F6470(u8 *mask, u8 *identifier);
typedef struct { s32 w[2]; } DnasInitEncryptView;
typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} DnasInitEncryptView2;
extern DnasInitEncryptView D_003CF358 __attribute__((section(".data")));
extern u8 D_003CA128[];
extern s32 D_003FCEC0[];
extern s32 func_003FF720(s32 *);
extern s32 func_003FF7F0(s32, void *, s32);
extern s32 func_003FD478(s32 *);
extern s32 func_003FD588(s32, void *, DnasInitEncryptView2 *);
extern s32 func_003FF2D0(s32, s32, void *, s32);
extern void func_003FF788(s32 *);

/* Set up an encryption context for key_data, key_type and the selected
 * algorithm parameters. Store it in output and return the library status. */
s32 func_003F64B0(s32 key_data, void *algorithm, s32 provider, s32 mode, s32 *params, void *key_type, s32 *output) {
    DnasInitEncryptView label = D_003CF358;
    DnasInitEncryptView2 info;
    s32 key_handle = 0;
    s32 context = 0;
    s32 ret;

    while ((ret = func_003FF720(&key_handle)) == 0 && (ret = func_003FF7F0(key_handle, key_type, key_data)) == 0
           && (ret = func_003FD478(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = (s32)params;
        info.label = (s32)func_003F6470((u8 *)D_003CA128, (u8 *)&label);
        info.flags = 0;
        ret = func_003FD588(context, D_003FCEC0, &info);
        if (ret == 0) {
            ret = func_003FF2D0(context, key_handle, algorithm, 0);
        }
        break;
    }
    func_003FF788(&key_handle);
    *output = context;
    return ret;
}
