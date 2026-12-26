/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "menu_entry_array.h"
#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

extern s32 tlsv1_client_method_uninitialized;
extern PalMenuConnectionMethods tlsv1_client_method_data;
extern PalMenuConnectionMethods D_00499DD0;
extern PalMenuConnectionMethods *func_L00_00508A18(void);
extern s32 ssl3_connect(void *object);
extern void *tls1_get_client_method(s32 type);

PalMenuConnectionMethods *tlsv1_client_method(void)
{
    if (tlsv1_client_method_uninitialized != 0) {
        tlsv1_client_method_uninitialized = 0;
        tlsv1_client_method_data = *func_L00_00508A18();
        tlsv1_client_method_data.f14 = ssl3_connect;
        tlsv1_client_method_data.f4C = tls1_get_client_method;
    }
    return &tlsv1_client_method_data;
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

void *tls1_get_client_method(s32 type)
{
    if (type == 0x301) {
        return tlsv1_client_method();
    }
    return NULL;
}

s64 tls1_get_default_timeout(void)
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

s32 tls1_new(PalMenuConnection *connection)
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

void tls1_clear(PalMenuConnection *connection)
{
    ssl3_clear(connection);
    connection->type = 0x301;
}
