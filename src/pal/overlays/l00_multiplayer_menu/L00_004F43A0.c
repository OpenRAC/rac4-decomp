/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_00126BD0(s32 id);
extern s32 D_L00_00498C88[];
extern s32 D_00498D84[];

s32 func_L00_004F43A0(void)
{
    func_00126BD0(D_L00_00498C88[0]);
    D_00498D84[0] = -1;
    return 0;
}
