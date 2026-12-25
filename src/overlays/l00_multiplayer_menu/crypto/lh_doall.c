/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/levels.h"

s32 lh_doall_arg();

/* Calls a function on every entry of a hash table, with no extra argument. */
void lh_doall(s32 table, s32 callback) {
    lh_doall_arg(table, callback, 0);
}
