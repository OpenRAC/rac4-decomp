/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"

typedef struct {
    char _p0[0x30];
    void *buffer;
    s32 block_size;
} Object;

extern void func_00403308(void *, s32, s32);
extern void lib_free(void *);
extern void func_0040A0D0__pal(Object *);

/* Wipes and frees the RSA block buffer, then releases the base object. */
void rsa_object_free(Object *rsa)
{
    func_00403308(rsa->buffer, 0, rsa->block_size);
    lib_free(rsa->buffer);
    func_0040A0D0__pal(rsa);
}
