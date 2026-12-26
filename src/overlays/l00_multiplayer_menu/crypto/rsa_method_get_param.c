/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

/* C adapted from rac3-decomp func_L39_004E44A8 */

extern char rsa_default_digest_name[];
extern s32 bn_num_bits(s32 *);

typedef struct MethodInfo {
    s32 f0;
    char *name;
} MethodInfo;

typedef struct MethodEntry {
    MethodInfo *method;
} MethodEntry;

typedef struct RsaKeyBody {
    s32 f0;
    s32 modulus[15];
    s32 factor_count;
    s32 pad44[3];
    MethodEntry **factor_methods;
    MethodEntry *default_method;
} RsaKeyBody;

typedef struct RsaContext {
    s32 pad0[2];
    RsaKeyBody *key;
} RsaContext;

/* Answers two RSA method queries: 0x102 the algorithm name of entry index (0 is the default),
   0x103 the modulus size in bytes. */
s32 rsa_method_get_param(RsaContext *ctx, s32 command, s32 index, void *result) {
    RsaKeyBody *key = ctx->key;
    MethodEntry *e;
    char *name;

    if (command == 0x102) {
        if (index == 0) {
            e = key->default_method;
        } else {
            if (key->factor_count < index) {
                index = key->factor_count;
            }
            if (key->factor_methods == 0) {
                e = 0;
            } else {
                e = key->factor_methods[index - 1];
            }
        }
        if (e == 0 || e->method == 0) {
            name = rsa_default_digest_name;
        } else {
            name = e->method->name;
        }
        *(char **)result = name;
        return 0;
    }
    if (command == 0x103) {
        *(s32 *)result = (bn_num_bits(key->modulus) + 7) / 8;
        return 0;
    }
    return 2;
}
