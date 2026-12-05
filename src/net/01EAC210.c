/* cflags: @ee296 -O2 -G0 */
#include "common.h"

typedef struct { u16 id; u16 f2; } Id_4;
typedef struct { s32 f0; u32 n; Id_4 *ids; } Tbl_c;
extern s32 func_01EABF38(void **arg0);
extern void func_01EACB98(s32 idx, void *p);

/* Removes entry arg0 of the table at arg2 when it holds arg1, creating the table when arg2 is NULL. */
s32 func_01EAC210(u32 arg0, u32 arg1, Tbl_c *arg2) {
    if (arg2 == 0) {
        func_01EABF38((void **)&arg2);
    }
    if (arg1 == 0xFFFF) {
        return 0xDAC2;
    }
    if (arg2->f0 == 0 || arg0 >= arg2->n) {
        return 0xDAC2;
    }
    if (arg2->ids[arg0].id != arg1) {
        return 0xDAC2;
    }
    func_01EACB98(arg0, arg2);
    return 0;
}
