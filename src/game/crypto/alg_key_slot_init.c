/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct {
    s32 f0;
    s32 pool;
    char _p8[8];
    s32 provider;
    s32 provider_argument;
    void *run;
    char state_buffer[0xC];
} Obj;
void *lib_malloc(s32);
extern void alg_buffer_record_init(void *);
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
    slot->pool = pool;
    slot->f0 = 0;
    alg_buffer_record_init(slot->state_buffer);
    slot->run = alg_key_slot_run;
    slot->provider = provider;
    slot->provider_argument = provider_argument;
    return slot;
}
