#include "common.h"
#include "names/levels.h"

// Build request arg1 (for type 1 with its two sub-blocks and name) and pass it to `lh_retrieve`.

typedef struct Type1 {
    s32 f0;
    void *f4;
    char _p8[0x10 - 0x8];
    s32 f10;
    void *f14;
    char _p18[0x30 - 0x18];
    s32 f30;
    char _p34[0x44 - 0x34];
    s32 f44;
    char _p48[0x60 - 0x48];
} Type1;

extern void lh_retrieve(s32 arg0, Type1 *arg1);

/* Builds a search key for a type and subject name and looks it up in the hash table. */
void X509_OBJECT_retrieve_by_subject(s32 table, s32 type, s32 name) {
    Type1 r;

    r.f0 = type;
    if (type == 1) {
        r.f4 = &r.f10;
        r.f14 = &r.f30;
        r.f44 = name;
    }
    lh_retrieve(table, &r);
}
