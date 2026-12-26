#include "common.h"
#include "names/levels.h"

// Build request arg1 (for type 1 with its two sub-blocks and name) and pass it to `lh_retrieve`.

typedef struct X509ObjectKey {
    s32 object_type;
    void *data;
    char _p8[0x10 - 0x8];
    s32 f10;
    void *f14;
    char _p18[0x30 - 0x18];
    s32 f30;
    char _p34[0x44 - 0x34];
    s32 subject_name;
    char _p48[0x60 - 0x48];
} X509ObjectKey;

extern void lh_retrieve(s32 arg0, X509ObjectKey *arg1);

/* Builds a search key for a type and subject name and looks it up in the hash table. */
void X509_OBJECT_retrieve_by_subject(s32 table, s32 type, s32 name) {
    X509ObjectKey r;

    r.object_type = type;
    if (type == 1) {
        r.data = &r.f10;
        r.f14 = &r.f30;
        r.subject_name = name;
    }
    lh_retrieve(table, &r);
}
