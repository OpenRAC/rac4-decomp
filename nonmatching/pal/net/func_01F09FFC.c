/* cflags: @ee296 -Os -G0 -mno-split-addresses */
/* PAL SCES_532.85 near draft.
 * BYTES 2/176 (2 words differ).
 * The typed eight-byte records retain the two-word near score. Branches at +0x58 and +0x7C are
 * likely where retail uses ordinary branches. The caller must provide five live slots, a valid
 * key and a valid value. Reuse the shared registry entry type and reconcile the diagnostic and
 * registrar declarations before integration.
 * Relocation bindings and private interfaces still require independent verification.
 * Reproduce: python3 tools/check_func.py --version pal func_01F09FFC__pal nonmatching/pal/net/func_01F09FFC.c --diff
 */
#include "common.h"

typedef struct RegistryEntry {
    s32 name;
    s32 value;
} RegistryEntry;

extern s32 func_01F09CAC(s32 *, s32);
extern void func_01F09D00(RegistryEntry *, s32, s32);
extern s32 func_01F09EFC(char *);
extern void func_01F0C090(char *, s32);
extern char D_0019E5C0[];

void func_01F09FFC__pal(RegistryEntry *entry, s32 name, s32 value)
{
    s32 i;
    if (name == 0 || value == 0) {
        func_01F0C090(D_0019E5C0, 0x8F);
    }
    i = 0;
    for (;;) {
        func_01F09CAC(&entry->name, name);
        if (func_01F09EFC((char *)entry)) {
            func_01F09D00(entry, name, value);
            break;
        }
        if (++i >= 5) {
            func_01F0C090(D_0019E5C0, 0xA5);
            break;
        }
        entry++;
    }
}
