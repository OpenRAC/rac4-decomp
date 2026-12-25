#include "common.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/resident_data.h"

typedef struct Object {
    u8 pad00[0x20];
    s8 state;
    u8 pad21[7];
    struct Object *next;
    u8 pad2C[8];
    u16 flags;
    u8 pad36[0x72];
    void (*update)(struct Object *);
    u8 padAC[0x10];
    s16 classId;
} Object;

extern s32 D_00171FC8[];
extern s32 game_state;
extern s32 D_0021EC14;
extern s32 D_00222548;
extern void *D_00222478;
extern Object *moby_active_list;
extern void local_hero_get(s32);
extern void gfx_set_fill_color(s32, s32, s32);
extern s32 func_004E0858(void);
extern void func_001634F0(f32);
extern s32 func_0048A230(s32, s32, void *);
extern void func_0048A290(s32, s32);
extern s32 func_L00_005D6FC8(void);
extern s32 func_0047F568(s32, s32, s32, s32, s32);
extern s32 func_L00_00676088(void);
extern void func_004E5590(void);
extern void func_004FE4A0(void);
extern s32 func_L00_005E3940(void *);
extern void func_004FE4D8(void);
extern void moby_update_bounds(Object *);
extern void func_0046E728(Object *);
extern void func_004EB388(s32);
extern void func_00490BC8(void);
extern void func_L00_00675FE0(void);

/* Run one frame of the level's object update: the menu checks, then every live object, then the trailing passes. */
void func_L00_0067FB70(s32 pass) {
    Object *object;
    s32 status;

    if (pass == 0) {
        local_hero_get(0);
    }
    gfx_set_fill_color(0, 0, 0);
    D_00171FC8[0] = 0x400;
    D_00171FC8[1] = 0x400;
    func_004E0858();
    func_001634F0(0.0f);
    if (func_0048A230((s32)&D_00222548, D_0021EC14, &status) != 0 && status == 4) {
        func_0048A290((s32)&D_00222548, D_0021EC14);
    }
    if (func_L00_005D6FC8() == 3 && game_state == 0) {
        if (func_0047F568(4, 1, 1, 0, 0) == 0) {
            return;
        }
    }
    if (func_L00_00676088() != 0) {
        return;
    }
    func_004E5590();
    func_004FE4A0();
    moby_active_list = (Object *)func_L00_005E3940(&D_00222478);
    func_004FE4D8();
    object = moby_active_list;
    while (object != 0) {
        if (object->state >= 0) {
            if (object->classId == 0xDC1) {
                object->update(object);
                if (!(object->flags & 4)) {
                    moby_update_bounds(object);
                }
            } else if (object->classId == 0xCB2 || object->classId == 0xB02 || object->classId == 0x259 ||
                       object->classId == 0xA5C || object->classId == 0x1192) {
                func_0046E728(object);
                moby_update_bounds(object);
            }
        }
        object = object->next;
    }
    func_004EB388(0);
    func_00490BC8();
    func_L00_00675FE0();
}
