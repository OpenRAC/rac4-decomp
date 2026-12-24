/* cflags: @ee296 -Os -G0 -mno-split-addresses -fno-optimize-sibling-calls */
#include "common.h"
#include "net_registry.h"
#include "network_diagnostic.h"

extern char *func_01F09C6C(RegistryEntry *);
extern void func_01F09E94(RegistryEntry *);
extern s32 func_0011AB04(const char *);
extern void func_01EEDCD0(char *, const char *, s32);
extern char D_0019E5C0[];

/* Returns an entry's text; one without a text is reported. */
const char *func_01F09C2C(const RegistryEntry *entry) {
    if (entry->value == NULL) {
        func_01F0C090(D_0019E5C0, 0x2A);
    }
    return entry->value;
}

/* Copies the two strings of the first non-empty of five entries into the caller's buffers, then releases it. */
void func_01F0A16C(RegistryEntry *entries, char *first, s32 first_size, char *second, s32 second_size) {
    s32 i;
    s32 found = 0;
    RegistryEntry *entry;
    const char *text;

    for (i = 0; i < 5; i++) {
        if (func_0011AB04(func_01F09C2C(&entries[i])) == 0) {
            continue;
        }
        found = i;
        break;
    }
    entry = &entries[found];
    text = func_01F09C2C(entry);
    if (func_0011AB04(text) > first_size) {
        func_01F0C090(D_0019E5C0, 0xD5);
    }
    func_01EEDCD0(first, text, first_size);
    text = func_01F09C6C(entry);
    if (func_0011AB04(text) > second_size) {
        func_01F0C090(D_0019E5C0, 0xDC);
    }
    func_01EEDCD0(second, text, second_size);
    func_01F09E94(entry);
}
