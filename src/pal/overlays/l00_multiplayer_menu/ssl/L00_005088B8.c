/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"
#include "names/pal/levels.h"

extern s32 D_00499D6C;
extern PalMenuConnectionMethods D_00466C40;
extern PalMenuConnectionMethods D_00499DD0;
extern PalMenuConnectionMethods *func_L00_00508A18(void);
extern s32 ssl3_connect(void *object);
extern void *func_L00_00508888(s32 type);

PalMenuConnectionMethods *func_L00_005088B8(void)
{
    if (D_00499D6C != 0) {
        D_00499D6C = 0;
        D_00466C40 = *func_L00_00508A18();
        D_00466C40.f14 = ssl3_connect;
        D_00466C40.f4C = func_L00_00508888;
    }
    return &D_00466C40;
}

extern void sk_zero(void *array);

/* Frees a pointer stack's item array and the stack itself; a null stack is ignored. */
void sk_free(MenuEntryArray *array)
{
    if (array != NULL) {
        if (array->entries != NULL) {
            crypto_free(array->entries);
        }
        crypto_free(array);
    }
}

void *func_L00_00508888(s32 type)
{
    if (type == 0x301) {
        return func_L00_005088B8();
    }
    return NULL;
}

s64 func_L00_00508A10(void)
{
    return 0x1C20;
}

PalMenuConnectionMethods *func_L00_00508A18(void)
{
    return &D_00499DD0;
}

/* Calls the release function on every non-null entry of a pointer stack, then empties it. */
void sk_clear_items(MenuEntryArray *array, MenuEntryRelease release)
{
    s32 index;

    if (array != NULL) {
        for (index = 0; index < array->count; index++) {
            void *entry = array->entries[index];

            if (entry != NULL) {
                release(entry);
            }
        }
        sk_zero(array);
    }
}

extern s32 ssl3_new(PalMenuConnection *connection);
extern void ssl3_free(PalMenuConnection *connection);
extern void ssl3_clear(PalMenuConnection *connection);

s32 func_L00_00508A28(PalMenuConnection *connection)
{
    if (ssl3_new(connection) == 0) {
        return 0;
    } else {
        connection->methods->f08(connection);
        return 1;
    }
}

void func_L00_00508A70(PalMenuConnection *connection)
{
    ssl3_free(connection);
}

void func_L00_00508A78(PalMenuConnection *connection)
{
    ssl3_clear(connection);
    connection->type = 0x301;
}
