/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/l00_hash_table.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[4];
    HashTable *table;
    u8 pad08[0x1C];
    void (*releaseResource)(void *);
} Record;

extern Record D_0049E9E0;

Record *func_L00_00517D08(void)
{
    return &D_0049E9E0;
}
extern s32 func_L00_004FAFC0(s32 code, s32 level, const char *file, s32 line);
extern void func_L00_004F8EB0(HashTable *table);
extern const char D_004AD218[];

/* Frees the error string hash table of the library globals under lock 1. */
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

extern void func_L00_004F89C8(s32 group, s32 code, s32 reason, const char *file, s32 line);

/* Runs the installed DSA destructor on a DSA object, or records an error if there is none. */
/* Release typed resource data through the registered callback. */
void dsa_free(void *data)
{
    void (*callback)(void *) = func_L00_00517D08()->releaseResource;
    if (callback == NULL) {
        func_L00_004F89C8(10, 0x67, 14, NULL, 0);
    } else {
        callback(data);
    }
}
