/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/game.h"
#include "names/pal/game_data.h"

typedef struct {
    char _p0[0xC];
    char *methods;
    char _p10[0x20];
    char f30[8];
} RsaCipher;

extern char rsa_object_methods[];
extern s32 alg_object_new(RsaCipher *, s32, s32, s32);
extern void mem_set_checked(void *, s32, s32);

/* Initializes the base crypto object, clears its eight byte private area and installs the RSA
   method table. */
void rsa_object_init(RsaCipher *rsa, s32 arg, s32 owner)
{
    alg_object_new(rsa, arg, owner, 0);
    mem_set_checked(rsa->f30, 0, 8);
    rsa->methods = rsa_object_methods;
}
