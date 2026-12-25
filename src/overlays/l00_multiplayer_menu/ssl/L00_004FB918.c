/* cflags: @ee29 -O2 -G0 */
#include "common.h"
/* C adapted from rac3-decomp func_L39_004BFB18 */

typedef struct Type1 Type1;

extern Type1 D_00498EC0;
extern void func_L00_004FB8D0(void);

/* Initializes the connection method storage and returns its address. */
Type1 *func_L00_004FB918(void)
{
    func_L00_004FB8D0();
    return &D_00498EC0;
}
