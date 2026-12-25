/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 f4;
    char _p8[8];
    s32 f10;
    s32 f14;
    void *f18;
    char f1C[0xC];
} Obj;
void *lib_malloc(s32);
extern void func_00403210(void *);
extern void alg_key_slot_run(void);
/* Sets up a key slot, allocating it when o is null, with the given provider and the key slot
   runner as its method. Returns the slot, or null when allocation fails. */
Obj *alg_key_slot_init(Obj *slot, s32 pool, s32 provider, s32 provider_argument) {
    if (slot == 0) {
        slot = lib_malloc(0x28);
        if (slot == 0) {
            return 0;
        }
    }
    slot->f4 = pool;
    slot->f0 = 0;
    func_00403210(slot->f1C);
    slot->f18 = alg_key_slot_run;
    slot->f10 = provider;
    slot->f14 = provider_argument;
    return slot;
}
