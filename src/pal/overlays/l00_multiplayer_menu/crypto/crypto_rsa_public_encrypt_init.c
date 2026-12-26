/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* OpenRAC/rac3-decomp references: func_L39_004DC1F0, func_L39_004DC310, func_L39_004DC430, func_L39_004DC550. */
#include "menu_object_dispatch.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x1C];
    MenuDispatchObject *dispatch;
} MenuCallbackContext;

typedef struct MenuPropertyTable MenuPropertyTable;

typedef struct {
    u8 pad00[0x10];
    s32 kind;
} MenuPropertyEntry;

extern void *crypto_random_get_method_pal(void);
extern s32 crypto_attrs_set(MenuPropertyTable *, s32, s32, s32, void *, s32, s32);
extern s32 crypto_attrs_find(MenuPropertyTable *, s32, s32, s32 *, MenuPropertyEntry **, s32);
extern void *rsa_builtin_method(void);
extern s32 crypto_method_init(MenuDispatchObject *, void *, MenuPropertyTable *, s32, s32);

static inline s32 initialize_menu_dispatch(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    s32 position;
    MenuPropertyEntry *entry;
    s32 status;

    position = 0;
    if (properties == NULL) {
        return 0x2721;
    }
    if (context->dispatch == NULL) {
        return 0x2722;
    }

    status = crypto_attrs_set(properties, 1, 2, 0, crypto_random_get_method_pal(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = crypto_attrs_find(properties, 0x10, 0x1001, &position, &entry, 0);
    if (status != 0) {
        return status;
    }
    if (entry == NULL) {
        return 0x2718;
    }
    if (entry->kind == 1) {
        return crypto_method_init(context->dispatch, rsa_builtin_method(), properties, 0, 0);
    }
    return 0x271B;
}

/* Binds the random generator to params and initializes the RSA method for the operation. Returns
   0, or an error for missing or unsupported key data. */
s32 crypto_rsa_public_encrypt_init(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}

s32 crypto_rsa_public_decrypt_init(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}

s32 crypto_rsa_private_encrypt_init(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}

s32 crypto_rsa_private_decrypt_init(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}
