/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct DsaKey {
    char _p0[0xC];
    s32 p;
    s32 q;
    s32 g;
} DsaKey;

typedef struct EvpPkey {
    s32 type;
    char _p4[0x8];
    DsaKey *dsa;
} EvpPkey;

void ERR_put_error(int, int, int, int, int);
s32 evp_pkey_missing_parameters(EvpPkey *);
void bn_free(s32);
s32 bn_dup(s32);

/* Copies the DSA p, q and g from one key into another. Returns 0 if the types differ or the
   source lacks parameters. */
s64 evp_pkey_copy_parameters(EvpPkey *to, EvpPkey *from) {
    s32 number;

    if (to->type != from->type) {
        ERR_put_error(6, 0x68, 0x66, 0, 0);
        return 0;
    }
    if (evp_pkey_missing_parameters(from) != 0) {
        ERR_put_error(6, 0x68, 0x73, 0, 0);
        return 0;
    }
    if (to->type == 0x74) {
        number = bn_dup(from->dsa->p);
        if (number == 0) {
            return 0;
        }
        if (to->dsa->p != 0) {
            bn_free(to->dsa->p);
        }
        to->dsa->p = number;
        number = bn_dup(from->dsa->q);
        if (number == 0) {
            return 0;
        }
        if (to->dsa->q != 0) {
            bn_free(to->dsa->q);
        }
        to->dsa->q = number;
        number = bn_dup(from->dsa->g);
        if (number == 0) {
            return 0;
        }
        if (to->dsa->g != 0) {
            bn_free(to->dsa->g);
        }
        to->dsa->g = number;
    }
    return 1;
}
