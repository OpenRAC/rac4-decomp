/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "net_registry.h"
#include "network_diagnostic.h"
#include "names/net.h"

typedef struct {
    u8 pad0[0x8B7C];
    s32 f8B7C;
} Type2;

typedef struct {
    u8 pad0[0xAC];
    Type2 *fAC;
    u8 padB0[0x30C8 - 0xB0];
    RegistryEntry *f30C8;
    s32 f30CC;
} Type1;

extern void func_01EED528(s32);
extern void func_01F086EC(Type2 *);
extern void func_01F0A16C(RegistryEntry *, char *, s32, char *, s32);
extern void func_01EEF178(Type1 *, char *, char *);
extern char D_0019C400[];

/* Returns 0 after asking for module 0x1F to start when it is not loaded yet. Otherwise polls the
   pending connection and, once two strings have arrived, hands them on; returns 1. */
s32 func_01EEFD40(Type1 *session) {
    char first_string[0x101];
    char second_string[0x101];

    if (session->f30CC == 0) {
        func_01EED528(0x1F);
        if (session->f30CC == 0) {
            assert_fail(D_0019C400, 0x753);
        }
        return 0;
    }
    if (session->fAC != 0) {
        func_01F086EC(session->fAC);
        if (session->fAC->f8B7C == 0 && ui_form_fields_has_value(session->f30C8) != 0) {
            func_01F0A16C(session->f30C8, first_string, 0x101, second_string, 0x101);
            func_01EEF178(session, first_string, second_string);
        }
    }
    return 1;
}
