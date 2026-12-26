#include "common.h"
#include "names/level_01.h"
#include "names/levels.h"

extern void *func_L00_005DEBD0(s32, s32, s32);
extern void camera_scene_start(s32);
extern u8 *mission_get_record(s32);
s32 current_mission = 0;
extern s32 moby_array;

// Looks up the current record; runs `camera_scene_start` on its +0xC id, or else checks
// the +0x10 object's callbacks (tables 0x14 then 0x13).
s32 mission_start_scene(void) {
    u8 *rec = mission_get_record(current_mission);
    s32 id;
    s32 id2;
    u8 *obj;
    void *a;
    void *b;

    if (rec != 0) {
        id = *(s32 *)(rec + 0xC);
        if (id != -1) {
            camera_scene_start(id);
            return 1;
        }
        id2 = *(s32 *)(rec + 0x10);
        if (id2 != -1) {
            obj = (u8 *)(moby_array + (id2 << 8));
            a = func_L00_005DEBD0(*(s16 *)(obj + 0xBC), 0x13, 0xC);
            b = func_L00_005DEBD0(*(s16 *)(obj + 0xBC), 0x14, 8);
            if (a != 0) {
                if (*(void **)((u8 *)a + 4) == 0 || b == 0) return 0;
                if (*(void **)((u8 *)b + 4) == 0) return 0;
                if (((s32 (*)(void *))*(void **)((u8 *)b + 4))(obj) != 0) return 0;
                ((s32 (*)(void *))*(void **)((u8 *)a + 4))(obj);
                return 1;
            }
        }
    }
    return 0;
}
