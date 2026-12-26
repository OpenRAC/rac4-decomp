/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
#include "common.h"
#include "pal/l00_hash_table.h"
#include "names/pal/level_00.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad[4];
    HashTable *table;
    u8 pad08[0x1C];
    void (*releaseResource)(void *);
} Record;

extern Record D_0049E9E0;

Record *crypto_lib_state_get(void)
{
    return &D_0049E9E0;
}
extern s32 crypto_lock_pal(s32 code, s32 level, const char *file, s32 line);
extern void lh_free(HashTable *table);
extern const char str_err_c_2[];

/* Frees the error string hash table of the library globals under lock 1. */
void func_L00_0051A350__pal(void) {
    Record *obj;
    const char *file;
    HashTable *table;

    obj = crypto_lib_state_get();
    file = str_err_c_2;
    crypto_lock_pal(9, 1, file, 0x13E);
    table = obj->table;
    if (table != NULL) {
        lh_free(table);
        obj->table = NULL;
    }
    crypto_lock_pal(10, 1, file, 0x14D);
}

extern void ERR_put_error_pal(s32 group, s32 code, s32 reason, const char *file, s32 line);

/* Runs the installed DSA destructor on a DSA object, or records an error if there is none. */
/* Release typed resource data through the registered callback. */
void dsa_free(void *data)
{
    void (*callback)(void *) = crypto_lib_state_get()->releaseResource;
    if (callback == NULL) {
        ERR_put_error_pal(10, 0x67, 14, NULL, 0);
    } else {
        callback(data);
    }
}
