/* cflags: @ee29 -O2 -G0 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

typedef struct Type1 {
    u8 f0[4];
    int f4;
    u8 f8[4];
    void **fC;
} Type1;

extern void *crypto_attrs_new(void);
extern void crypto_attrs_free(void *);
extern int crypto_attrs_insert(void *, void *, int);

/* Inserts every non-null entry of one attribute list into another, allocating the destination
   when none is given. Returns null on failure and frees the list. */
void *crypto_attrs_copy(void *dest, Type1 *source, int flags)
{
    void *attrs;
    int count;
    int i;
    void *entry;

    if (!dest) {
        attrs = crypto_attrs_new();
        if (!attrs)
            return 0;
    } else {
        attrs = dest;
    }
    i = 0;
    count = source->f4;
    if (count > 0) {
        do {
            entry = source->fC[i];
            if (entry) {
                if (crypto_attrs_insert(attrs, entry, flags))
                    goto fail;
                count = source->f4;
            }
            i++;
        } while (i < count);
    }
    return attrs;

fail:
    crypto_attrs_free(attrs);
    return 0;
}
