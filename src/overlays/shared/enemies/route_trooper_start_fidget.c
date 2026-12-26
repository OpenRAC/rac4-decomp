#include "common.h"
#include "names/levels.h"



s32 func_0058FF08(s32);
void func_00591BD8(u8 *, s32, s32);


/* Plays one of the trooper's two fidgets: state 6 when func_0058FF08(4) returns 0, probably a
   one in four draw, else state 5. */
void route_trooper_start_fidget(s32 moby) {
    if (func_0058FF08(4) == 0) {
        func_00591BD8((u8 *)moby, 6, -1);
        return;
    }
    func_00591BD8((u8 *)moby, 5, -1);
}
