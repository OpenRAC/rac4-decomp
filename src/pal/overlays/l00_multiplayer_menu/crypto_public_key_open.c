/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[0x1C];
    void *resource;
} MenuResourceOwner;

extern void *crypto_method_ctx_new(void);
extern void crypto_method_ctx_free(void *);

s32 crypto_public_key_open(MenuResourceOwner *object)
{
    void *resource = crypto_method_ctx_new();

    object->resource = resource;
    return resource == NULL ? 0x2715 : 0;
}

s32 crypto_public_key_close(MenuResourceOwner *object)
{
    if (object->resource != NULL)
        crypto_method_ctx_free(object->resource);
    return 0;
}

static inline s32 validateResourceValue(s32 value)
{
    return value == 1 ? 0 : 0x2722;
}

s32 func_L00_00519000(void *object, s32 value)
{
    return validateResourceValue(value);
}

s32 func_L00_00519010__pal(void *object, s32 value)
{
    return validateResourceValue(value);
}
