#include "common.h"
#include "names/game.h"
#include "names/game_data.h"

typedef struct { u8 pad[0x8C]; s16 type; } Obj;
typedef struct { u8 pad[0x10]; void (*fn)(Obj *); } TypeInfo;
extern TypeInfo camera_type_handlers[];

/* Calls the handler at +0x10 of the 0x14-byte type record `camera_type_handlers`[o->type] with o, when there is one. */
void camera_run_pre_handler(Obj *o) {
    void (*fn)(Obj *) = camera_type_handlers[o->type].fn;
    if (fn != 0) {
        fn(o);
    }
}
