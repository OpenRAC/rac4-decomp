/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/game.h"

typedef struct { char _p0[0xC]; s32 fC; } Obj;
typedef struct { char _p0[4]; s32 (*f4)(s32 *, Obj *); } Ops;
extern s32 entry_list_find(Obj *);
extern s32 entry_list_append(Obj *, Ops *, s32);
/* Looks up the entry keyed by ops in the context list; when it is missing, builds one with the
   second method of ops and appends it. Returns 0x212 or 0x211 for a missing or uninitialized
   context. */
s32 alg_fetch_or_make_entry(Obj *context, s32 *entry, Ops *ops) {
    s32 r;
    if (context == 0) {
        return 0x212;
    }
    if (context->fC == 0) {
        return 0x211;
    }
    r = entry_list_find(context);
    if (r == 0) {
        return r;
    }
    r = ops->f4(entry, context);
    if (r != 0) {
        return r;
    }
    return entry_list_append(context, ops, *entry);
}
