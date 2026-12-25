/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing  */
#include "pal/l00_hash_table.h"
#include "menu_entry_array.h"
#include "names/pal/core.h"
#include "names/pal/levels.h"

typedef struct {
    s32 length;
    const u8 *data;
} PalStreamSpan;
typedef struct {
    u8 pad00[8];
    s32 needsEncoding;
    PalStreamSpan *encoded;
} PalStreamRecord;

extern s32 func_L00_00536448(PalStreamRecord *);
extern void *libc_memcpy(void *, const void *, u32);

/* Encodes a distinguished name from its cached DER bytes, rebuilding them first when the name
   was modified. Returns the length or a negative error. */
s32 i2d_X509_NAME(PalStreamRecord *record, u8 **cursor)
{
    PalStreamSpan *encoded;
    s32 length;

    if (record == NULL) {
        return 0;
    }
    if (record->needsEncoding != 0) {
        length = func_L00_00536448(record);
        if (length < 0) {
            return length;
        }
    }
    encoded = record->encoded;
    length = encoded->length;
    if (cursor != NULL) {
        libc_memcpy(*cursor, encoded->data, length);
        *cursor += length;
    }
    return length;
}

typedef struct {
    u8 pad00[4];
    MenuEntryArray *entries;
    u8 pad08[4];
    void *data;
} PalRecordEntryStorage;

extern void buf_mem_free(void *);
extern void func_L00_00508310(MenuEntryArray *, MenuEntryRelease);
extern void X509_NAME_ENTRY_free(void *);

/* Frees a distinguished name: its bytes buffer, its entries and the struct. */
void X509_NAME_free(PalRecordEntryStorage *name)
{
    buf_mem_free(name->data);
    func_L00_00508310(name->entries, X509_NAME_ENTRY_free);
    crypto_free(name);
}
