/* cflags: -fno-schedule-insns */
#include "object_record_lookup.h"

/* PAL SCES_532.85 near miss.
 * BYTES 40/272. The saved registers differ in the same way as func_L41_0044D828. The destroy callback uses the other slot.
 * Reproduce: python3 tools/check_func.py --version pal func_L41_0044D938 nonmatching/pal/l41_battledome_tower/func_L41_0044D938.c --diff
 */
typedef struct Manager Manager;
struct Manager {
    u8 pad0[8];
    s32 (*filter)(void *);
    u8 padC[12];
    void (*destroy)(void *);
};

typedef struct {
    u8 pad0[0x30];
    u64 flags;
    u8 pad38[0x60];
    s32 active;
    u8 pad9C[0x20];
    s16 type;
} Entity;

extern Entity *D_00379F60[64];

/* Drops type-0x2628 entities the manager's filter does not keep. */
void func_L41_0044D938(s32 arg0) {
    Manager *manager = func_0046D428(0x2628, 0, 0x20);
    s32 i;

    if (manager != 0 && manager->filter != 0) {
        Entity **ptr = D_00379F60;

        for (i = 0x3F; i >= 0; i--, ptr++) {
            Entity *e = *ptr;

            if (e != 0 && (((e->flags & ((u64)0x8208 << 29)) != ((u64)0x8200 << 23)) || e->active != 0) && e->type == 0x2628 && (arg0 == -1 || manager->filter(e) != arg0)) {
                manager->destroy(e);
            }
        }
    }
}
