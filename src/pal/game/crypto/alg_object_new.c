/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0xC];
    char *fC;
    char _p10[4];
    s32 f14;
    s32 f18;
    s32 (*f1C)();
    char f20[0xC];
    s32 f2C;
} Channel;

extern char D_003CD390[];
extern void *lib_malloc(s32);
extern void alg_obj_base_init(Channel *, s32);
extern void func_00403210__pal(void *);
extern s32 alg_object_run_method();

/* Creates an algorithm object, allocating it when channel is null, with the D_003CD390 method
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
    func_00403210__pal(object->f20);
    object->f1C = alg_object_run_method;
    object->fC = D_003CD390;
    object->f14 = provider;
    object->f18 = provider_argument;
    object->f2C = 0;
    return object;
}
