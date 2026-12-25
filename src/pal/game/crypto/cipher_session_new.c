/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0xC];
    char *fC;
    char cipher_slot[0x2C];
    char key_slot[0x28];
    s32 padding_mode;
    s32 chaining_mode;
    char _p6C[0xC];
} Object;

extern char D_003CCF48[];
extern void *lib_malloc(s32);
extern void func_00403308(void *, s32, s32);
extern void alg_obj_base_init(Object *, s32);
extern void alg_cipher_slot_init(void *, s32, s32, s32);
extern void alg_key_slot_init(void *, s32, s32, s32);

/* Builds a cipher session, allocating it when object is null: stores the padding and chaining
   modes and sets up its cipher slot and key slot. Returns the session, or null when allocation
   fails. */
Object *cipher_session_new(Object *object, s32 pool, s32 key_provider, s32 key_argument, s32 cipher_provider, s32 cipher_argument, s32 padding_mode, s32 chaining_mode)
{
    if (object == NULL) {
        object = lib_malloc(0x78);
        if (object == NULL) {
            return NULL;
        }
    }
    func_00403308(object, 0, 0x78);
    alg_obj_base_init(object, pool);
    object->fC = D_003CCF48;
    object->padding_mode = padding_mode;
    object->chaining_mode = chaining_mode;
    alg_cipher_slot_init(object->cipher_slot, pool, cipher_provider, cipher_argument);
    alg_key_slot_init(object->key_slot, pool, key_provider, key_argument);
    return object;
}
