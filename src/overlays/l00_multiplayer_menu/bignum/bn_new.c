#include "common.h"
#include "names/levels.h"
void *crypto_malloc(s32);                   /* extern */

/* Allocates an empty bignum flagged as heap-owned; returns null if allocation fails. */
void *bn_new(void) {
    void *bn;
    void *result;

    bn = crypto_malloc(0x14);
    result = NULL;
    if (bn != NULL) {
        (*(s32 *)((u8 *)(bn) + 4)) = 0;
        (*(s32 *)((u8 *)(bn) + 0x10)) = 1;
        (*(s32 *)((u8 *)(bn) + 0xC)) = 0;
        (*(s32 *)((u8 *)(bn) + 8)) = 0;
        (*(s32 *)((u8 *)(bn) + 0)) = 0;
        result = bn;
    }
    return result;
}
