/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "names/core.h"
#include "names/levels.h"
/* C adapted from rac3-decomp func_L39_004BCA88 (the same code in both games; it is OpenSSL's lh_new). */

typedef struct {
    void **buckets;
    s32  (*compare)(void *, void *);
    unsigned long (*hash)(void *);
    unsigned int bucket_count;
    unsigned int allocated_buckets;
    unsigned int split_index;
    unsigned int round_size;
    char _p1C[4];
    unsigned long expand_load;
    unsigned long f24;
    unsigned long f28;
    unsigned long f2C;
    unsigned long item_count;
    unsigned long f34;
    unsigned long f38;
    unsigned long f3C;
    unsigned long f40;
    unsigned long f44;
    unsigned long contraction_count;
    unsigned long f4C;
    unsigned long contraction_resize_count;
    unsigned long f54;
    unsigned long f58;
    unsigned long f5C;
    int f60;
} HashTable;

extern void *crypto_malloc(s32);
extern void crypto_free(void *);
extern s32 libc_strcmp(void *, void *);
extern unsigned long lh_string_hash(void *);

/* Allocates a table with 16 empty buckets and its default hash and compare callbacks. */
HashTable *lh_new(unsigned long (*arg0)(void *), s32 (*arg1)(void *, void *)) {
    HashTable *ret;
    int i;

    ret = crypto_malloc(sizeof(HashTable));
    if (ret == 0) {
        goto err0;
    }
    ret->buckets = crypto_malloc(sizeof(void *) * 16);
    if (ret->buckets == 0) {
        goto err1;
    }
    for (i = 0; i < 16; i++) {
        ret->buckets[i] = 0;
    }
    ret->compare = (arg1 == 0) ? libc_strcmp : arg1;
    ret->hash = (arg0 == 0) ? lh_string_hash : arg0;
    ret->bucket_count = 16 / 2;
    ret->allocated_buckets = 16;
    ret->split_index = 0;
    ret->round_size = 16 / 2;
    ret->expand_load = 512;
    ret->f24 = 256;
    ret->f28 = 0;
    ret->f2C = 0;
    ret->item_count = 0;
    ret->f34 = 0;
    ret->f38 = 0;
    ret->f3C = 0;
    ret->f40 = 0;
    ret->f44 = 0;
    ret->contraction_count = 0;
    ret->f4C = 0;
    ret->contraction_resize_count = 0;
    ret->f54 = 0;
    ret->f58 = 0;
    ret->f5C = 0;
    ret->f60 = 0;
    return ret;
err1:
    crypto_free(ret);
err0:
    return 0;
}
