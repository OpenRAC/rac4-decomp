/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/pal/levels.h"

/* Reference: OpenRAC/rac3-decomp d66fd792, func_L39_005083E0. */
extern void func_L00_005454F8(void);

void rsa_public_method_update(void)
{
    func_L00_005454F8();
}
