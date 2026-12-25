/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char _p0[0xC];
    char *methods;
    char _p10[0x20];
    char f30[8];
} Object;

extern char rsa_object_methods[];
extern s32 alg_object_new(Object *, s32, s32, s32);
extern void func_00403308(void *, s32, s32);

/* Initializes the base crypto object, clears its eight byte private area and installs the RSA
   method table. */
void rsa_object_init(Object *rsa, s32 arg, s32 owner)
{
    alg_object_new(rsa, arg, owner, 0);
    func_00403308(rsa->f30, 0, 8);
    rsa->methods = rsa_object_methods;
}
