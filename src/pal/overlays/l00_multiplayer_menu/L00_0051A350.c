/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/l00_hash_table.h"

typedef struct {
    u8 pad[4];
    HashTable *table;
} Record;

extern Record D_0049E9E0;

Record *func_L00_00517D08(void)
{
    return &D_0049E9E0;
}
extern s32 func_L00_004FAFC0(s32 code, s32 level, const char *file, s32 line);
extern void func_L00_004F8EB0(HashTable *table);
extern const char D_004AD218[];

void func_L00_0051A350__pal(void) {
    Record *obj;
    const char *file;
    HashTable *table;

    obj = func_L00_00517D08();
    file = D_004AD218;
    func_L00_004FAFC0(9, 1, file, 0x13E);
    table = obj->table;
    if (table != NULL) {
        func_L00_004F8EB0(table);
        obj->table = NULL;
    }
    func_L00_004FAFC0(10, 1, file, 0x14D);
}
