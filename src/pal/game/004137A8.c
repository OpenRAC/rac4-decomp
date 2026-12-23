/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct {
    char _p0[8];
    void *f8;
} Table;

extern void func_004137F0(Table *, s32);
extern void func_00403440(void *);

s32 func_004137A8__pal(Table **holder)
{
    func_004137F0(*holder, 0);
    func_00403440((*holder)->f8);
    func_00403440(*holder);
    *holder = NULL;
    return 0;
}
