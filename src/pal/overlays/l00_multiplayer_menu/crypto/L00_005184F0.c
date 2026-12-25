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

extern void *func_L00_00521390(void);
extern s32 crypto_attrs_set(MenuPropertyTable *, s32, s32, s32, void *, s32, s32);
extern s32 func_L00_00520DE8(MenuPropertyTable *, s32, s32, s32 *, MenuPropertyEntry **, s32);
extern void *func_L00_0051F350(void);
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

    status = crypto_attrs_set(properties, 1, 2, 0, func_L00_00521390(), 0, 0);
    if (status != 0) {
        return status;
    }
    status = func_L00_00520DE8(properties, 0x10, 0x1001, &position, &entry, 0);
    if (status != 0) {
        return status;
    }
    if (entry == NULL) {
        return 0x2718;
    }
    if (entry->kind == 1) {
        return crypto_method_init(context->dispatch, func_L00_0051F350(), properties, 0, 0);
    }
    return 0x271B;
}

/* Binds the random generator to params and initializes the RSA method for the operation. Returns
   0, or an error for missing or unsupported key data. */
s32 func_L00_005184F0(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}

s32 func_L00_00518610(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}

s32 func_L00_00518730(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}

s32 func_L00_00518850(MenuCallbackContext *context, MenuPropertyTable *properties)
{
    return initialize_menu_dispatch(context, properties);
}
