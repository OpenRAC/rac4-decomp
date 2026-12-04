/* cflags: @ee29 -O2 -G0 -fno-strict-aliasing */
/* PAL draft. SIZE ours 420 / disc 424. The replacement logic is reconstructed. Register allocation and the two error paths still differ. The wrapper at 0x00501560 has its own entry.
 * Compare from the PAL working checkout with tools/check_func.py --version pal.
 */
/* Reproduce with python3 tools/check_func.py --version pal func_L00_005013B8
 * nonmatching/pal/l00_multiplayer_menu/func_L00_005013B8.c --diff. */
#include "common.h"

typedef struct {
    s32 type;
    u8 pad04[8];
    void *f0C;
} MenuResourceEntry;

typedef struct {
    u8 pad00[4];
    void **f04;
    s32 f08;
    u8 pad0C[0x34];
    void *entries[10];
} MenuResources;

extern void *func_L00_004F80E0(void *);
extern s32 func_L00_00527A98(void *, void *);
extern void func_L00_005082C8(void *, void *);
extern void func_L00_0051A3C8(void);
extern s32 func_L00_00526EF0(void *);
extern s32 func_L00_004F86D8(void *, void *);
extern void func_L00_004F8720(void *);
extern void func_L00_004F7EA0(void *);
extern void func_L00_004F7FC0(void *);
extern void func_L00_004F89C8(s32, s32, s32, const char *, s32);

s32 func_L00_005013B8(MenuResources *resources, void *resource)
{
    void *key;
    s32 type;
    s32 index;
    s32 release = 0;
    void **secondary;
    void **entry;
    void **primary;

    key = func_L00_004F80E0(resource);
    if (key == NULL) {
        func_L00_004F89C8(0x14, 0xBF, 0x10C, NULL, 0);
        return 0;
    }
    type = func_L00_00527A98(resource, key);
    if (type < 0) {
        func_L00_004F89C8(0x14, 0xBF, 0xF7, NULL, 0);
        return 0;
    }
    index = type * 2;
    secondary = &resources->entries[1];
    entry = secondary + index;
    if (*entry != NULL) {
        func_L00_005082C8(key, *entry);
        func_L00_0051A3C8();
        if (((MenuResourceEntry *)*entry)->type != 6 ||
            (func_L00_00526EF0(((MenuResourceEntry *)*entry)->f0C) & 1) == 0) {
            if (func_L00_004F86D8(resource, *entry) == 0) {
                if ((u32)(type - 3) < 2) {
                    index = (type == 3 ? 4 : 3) * 2;
                    if (secondary[index] != NULL) {
                        release = func_L00_004F86D8(resource, secondary[index]) == 0;
                    } else {
                        release = 1;
                    }
                } else {
                    release = 1;
                }
            }
        }
    }
    if (release) {
        entry = secondary + index;
        func_L00_004F8720(*entry);
        *entry = NULL;
    }
    primary = &resources->entries[index];
    if (*primary != NULL) {
        func_L00_004F7EA0(*primary);
    }
    func_L00_004F7FC0(resource);
    *primary = resource;
    resources->f08 = 0;
    resources->f04 = &resources->entries[index];
    return 1;
}
