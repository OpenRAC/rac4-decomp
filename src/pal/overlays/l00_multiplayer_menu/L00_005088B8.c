/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "pal/l00_hash_table.h"
#include "pal/menu_connection.h"

extern s32 D_00499D6C;
extern PalMenuConnectionMethods D_00466C40;
extern PalMenuConnectionMethods D_00499DD0;
extern PalMenuConnectionMethods *func_L00_00508A18(void);
extern s32 func_L00_005026A8(void *object);
extern void *func_L00_00508888(s32 type);

PalMenuConnectionMethods *func_L00_005088B8(void)
{
    if (D_00499D6C != 0) {
        D_00499D6C = 0;
        D_00466C40 = *func_L00_00508A18();
        D_00466C40.f14 = func_L00_005026A8;
        D_00466C40.f4C = func_L00_00508888;
    }
    return &D_00466C40;
}

typedef struct {
    s32 count;
    void **entries;
} MenuEntryArray;

extern void func_L00_00508740(void *array);

void func_L00_00508838(MenuEntryArray *array)
{
    if (array != NULL) {
        if (array->entries != NULL) {
            func_L00_004FB228(array->entries);
        }
        func_L00_004FB228(array);
    }
}

void *func_L00_00508888(s32 type)
{
    if (type == 0x301) {
        return func_L00_005088B8();
    }
    return NULL;
}

s32 func_L00_00508A10(void)
{
    return 0x1C20;
}

PalMenuConnectionMethods *func_L00_00508A18(void)
{
    return &D_00499DD0;
}

void func_L00_00508780(MenuEntryArray *array, void (*release)(void *entry))
{
    s32 index;

    if (array != NULL) {
        for (index = 0; index < array->count; index++) {
            void *entry = array->entries[index];

            if (entry != NULL) {
                release(entry);
            }
        }
        func_L00_00508740(array);
    }
}

extern s32 func_L00_004FE7C8(PalMenuConnection *connection);
extern void func_L00_004FE888(PalMenuConnection *connection);
extern void func_L00_004FE948(PalMenuConnection *connection);

s32 func_L00_00508A28(PalMenuConnection *connection)
{
    if (func_L00_004FE7C8(connection) == 0) {
        return 0;
    } else {
        connection->methods->f08(connection);
        return 1;
    }
}

void func_L00_00508A70(PalMenuConnection *connection)
{
    func_L00_004FE888(connection);
}

void func_L00_00508A78(PalMenuConnection *connection)
{
    func_L00_004FE948(connection);
    connection->type = 0x301;
}
