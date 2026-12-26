/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

typedef struct X509NameEntry X509NameEntry;
struct X509NameEntry {
    char _p0[0xC];
    s32 set;
    s32 set_size;
};

typedef struct List {
    s32 count;
    X509NameEntry **items;
} List;

typedef struct ByteBuffer {
    s32 f0;
    s32 data;
} ByteBuffer;

typedef struct X509Name {
    s32 f0;
    List *entries;
    s32 modified;
    ByteBuffer *bytes;
} X509Name;

extern s32 buf_mem_grow(ByteBuffer *, s32);
extern void ASN1_put_object(void *, s32, s32, s32, s32);
extern s32 ASN1_object_size(s32, s32, s32);
extern s32 i2d_X509_NAME_ENTRY(X509NameEntry *arg0, s32 *arg1);

/* Rebuilds a distinguished name's cached DER bytes, entries with the same set number sharing a
   SET, and clears the modified flag. Returns the length, or -1 when the buffer cannot grow. */
s32 i2d_X509_NAME_entries(X509Name *name) {
    s32 cursor[4];
    s32 i;
    s32 set_length;
    s32 content_length;
    s32 set_number;
    X509NameEntry *set_head;
    X509NameEntry *entry;
    List *entries;
    ByteBuffer *bytes;
    s32 size;

    set_length = 0;
    content_length = 0;
    set_number = 0;
    set_head = 0;
    entries = name->entries;
    for (i = 0; i < entries->count; i++) {
        entry = entries->items[i];
        if (set_head == 0) {
            set_head = entry;
            set_length = 0;
        }
        if (entry->set != set_number) {
            content_length += ASN1_object_size(1, set_length, 0x11);
            set_head->set_size = set_length;
            set_head = entry;
            set_length = 0;
            set_number = entry->set;
        }
        set_length += i2d_X509_NAME_ENTRY(entry, 0);
    }
    content_length += ASN1_object_size(1, set_length, 0x11);
    if (set_head != 0) {
        set_head->set_size = set_length;
    }
    size = ASN1_object_size(1, content_length, 0x10);
    bytes = name->bytes;
    if (buf_mem_grow(bytes, size) != 0) {
    cursor[0] = bytes->data;
    ASN1_put_object(cursor, 1, content_length, 0x10, 0);
    set_number = -1;
    for (i = 0; i < entries->count; i++) {
        entry = entries->items[i];
        if (set_number != entry->set) {
            set_number = entry->set;
            ASN1_put_object(cursor, 1, entry->set_size, 0x11, 0);
        }
        i2d_X509_NAME_ENTRY(entry, cursor);
    }
    name->modified = 0;
    return size;
    }
    return -1;
}
