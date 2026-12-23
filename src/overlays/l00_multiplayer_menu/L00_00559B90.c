/* cflags: @ee296 @eeas -O2 -G0 */
/* Ported from rac3-decomp's func_L39_004D14E0 (src/levels/39_multiplayer_menu/L39_004D14C8.c, GPL-3.0), the same code in both games. */
#include "common.h"

typedef struct {
    s32 provider;
    s32 reserved;
    s32 mode;
    s32 params;
    s32 label;
    s32 flags;
} CipherParams;
typedef struct {
    u8 bytes[8];
} AlgorithmName;

extern AlgorithmName D_004B0BA8 __attribute__((section(".data")));
extern u8 D_004A8258[];
extern s32 func_L00_005306A0();
extern s32 func_L00_00559B50(void *, void *);
extern s32 func_003FD588(s32, void *, void *);
extern s32 func_L00_00532880(s32, s32, s32, s32);
extern s32 func_003FF720(s32 *);
extern s32 func_L00_00532DA0(s32, s32, s32);
extern s32 func_003FD478(s32 *);
extern void func_003FF788(s32 *);

/* Initialize decryption with key_data and key_type under the selected
 * algorithm parameters. Store the context in output and return the status. */
s32 func_L00_00559B90(s32 key_data, s32 algorithm, s32 provider, s32 mode, s32 params, s32 key_type, s32 *output) {
    AlgorithmName label;
    CipherParams info;
    s32 key_handle;
    s32 context;
    s32 ret;

    label = D_004B0BA8;
    key_handle = 0;
    context = 0;
    while ((ret = func_003FF720(&key_handle)) == 0
           && (ret = func_L00_00532DA0(key_handle, key_type, key_data)) == 0
           && (ret = func_003FD478(&context)) == 0) {
        info.provider = provider;
        info.reserved = 0;
        info.mode = mode;
        info.params = params;
        info.label = func_L00_00559B50(D_004A8258, &label);
        info.flags = 0;
        ret = func_003FD588(context, func_L00_005306A0, &info);
        if (ret == 0) {
            ret = func_L00_00532880(context, key_handle, algorithm, 0);
        }
        break;
    }
    func_003FF788(&key_handle);
    *output = context;
    return ret;
}
