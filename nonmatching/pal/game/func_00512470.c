/* cflags: @ee296 -O2 -G0 */
/* Not matching yet. BYTES 108/176 (39 words differ).
 * Differing instruction offsets include 0x4, 0x8, 0xC, 0x10 and later offsets.
 * Reproduce with
 * python tools/check_func.py --version pal func_00512470 nonmatching/pal/game/func_00512470.c --diff
 */
#include "common.h"

typedef struct HandleEntry HandleEntry;

typedef struct {
    u8 pad0[8];
    void (*activate)(HandleEntry *);
    void (*initialize)(HandleEntry *);
} HandleMethods;

struct HandleEntry {
    u32 handle;
    HandleEntry *next;
    HandleEntry *previous;
    HandleMethods *methods;
};

extern u32 D_00220C28;
extern s32 D_00220C20;
extern u32 D_00220C2C;
extern s32 D_00220C24;
extern s32 D_003D3820[];
extern u8 *D_00339270[];
extern HandleEntry *D_00339238[];

HandleEntry *func_00512470(u32 handle)
{
    u32 pool = (handle & D_00220C28) >> D_00220C20;
    s32 slot = (s32)((handle & D_00220C2C) >> D_00220C24);
    HandleEntry *entry = (HandleEntry *)(D_00339270[pool] + slot * D_003D3820[pool]);

    if (entry->handle == handle)
        return entry;
    entry = D_00339238[pool];
    while (entry != NULL) {
        if (entry->handle == handle)
            return entry;
        entry = entry->next;
    }
    return NULL;
}
