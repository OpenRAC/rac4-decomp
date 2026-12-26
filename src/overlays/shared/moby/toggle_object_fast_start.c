/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/levels.h"

void func_00568B98(void *, int, int);

/* Initialize the nested record and call the selected level function. */
void toggle_object_fast_start(void *arg0)
{
    void *record = *(void **)((u8 *)arg0 + 0xAC);
    *(s8 *)((u8 *)record + 0xC) = 1;
    *(s32 *)((u8 *)record + 8) = 0;
    func_00568B98(arg0, 1, -1);
}
