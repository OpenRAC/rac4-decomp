/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char _p0[0xC];
    char *methods;
    char _p10[4];
    s32 provider;
    s32 provider_argument;
    s32 (*run_method)();
    char buffer_record[0xC];
    s32 f2C;
} Channel;

extern char alg_object_vtable[];
extern void *lib_malloc(s32);
extern void alg_obj_base_init(Channel *, s32);
extern void alg_buffer_record_init(void *);
extern s32 alg_object_run_method();

/* Creates an algorithm object, allocating it when channel is null, with the `alg_object_vtable` method
   table and the object method runner. Returns it, or null. */
Channel *alg_object_new(Channel *object, s32 pool, s32 provider, s32 provider_argument)
{
    if (object == NULL) {
        object = lib_malloc(0x30);
        if (object == NULL) {
            return NULL;
        }
    }
    alg_obj_base_init(object, pool);
    alg_buffer_record_init(object->buffer_record);
    object->run_method = alg_object_run_method;
    object->methods = alg_object_vtable;
    object->provider = provider;
    object->provider_argument = provider_argument;
    object->f2C = 0;
    return object;
}
