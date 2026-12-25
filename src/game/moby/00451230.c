#include "common.h"
#include "object_record_lookup.h"
#include "names/game.h"

typedef s32 (*Fn)(s32, s32, s32, u8, s16, s32);
typedef struct { Fn fn; } Obj;
/* Looks up the callback registered under id 0x2034 and returns its result for arguments b to g,
   or 0 when there is none. */
s32 func_00451230(s32 a, s32 b, s32 c, s32 d, u8 e, s16 f, s32 g) {
    Obj *o = class_vtable_get(0x2034, 0, 4);
    if (o == 0) {
        return 0;
    }
    return o->fn(b, c, d, e, f, g);
}
