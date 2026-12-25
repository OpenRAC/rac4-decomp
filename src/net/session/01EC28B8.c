/* cflags: @ee296 -O2 -G0 */
#include "common.h"

extern s32 func_01EC2960(void *o);
extern s32 func_01EC29E8(void *o);

/* Runs one step of the query according to its state: 0 is idle, 1 is waiting. */
s32 func_01EC28B8(void *query) {
    s32 result = 0;
    if (query == NULL) return 2;
    switch (*(s32 *)((u8 *)query + 0x3C)) {
    case 0: result = func_01EC2960(query); break;
    case 1: result = func_01EC29E8(query); break;
    }
    return result;
}
