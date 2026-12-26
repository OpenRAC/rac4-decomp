#include "common.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef int u128 __attribute__((mode(TI)));

typedef struct PlayerCameraRecord {
    u8 pad[0x200];
    u8 data[0x30];
    u128 view_position;
    u8 pad2[0x2B0 - 0x240];
    s16 view_state;
    u8 pad3[0x2D0 - 0x2B2];
    f32 f2D0;
} PlayerCameraRecord;

typedef struct Camera {
    u8 pad[0x30];
    u128 position;
    u8 pad2[0x94 - 0x40];
    s32 player_index;
} Camera;

typedef struct Hero {
    u8 pad[0x25CC];
    s32 i25CC;
    u8 pad2[0x2662 - 0x25D0];
    u8 b2662;
    u8 pad3[0x2ECE - 0x2663];
    u8 b2ECE;
    u8 pad4[0x2ED0 - 0x2ECF];
    u8 b2ED0;
} Hero;

extern u8 mp_players[];
extern s32 is_multiplayer;

extern void *func_006A9160(s32);
extern void func_L00_005BCBF0(void *, void *, s32);

/* Copies the position and the 0x30 bytes of orientation data of the object's view onto the
   object, then sets a flag byte (+0x2662) in that view's player record under some view and
   player states; in view state 3, once the record's flag is already set, it also moves a timer
   to 1. */
void camera_copy_view_pose(Camera *obj) {
    PlayerCameraRecord *view = (PlayerCameraRecord *)(obj->player_index * 0x470 + mp_players);
    obj->position = view->view_position;
    func_L00_005BCBF0(obj, view->data, 0x30);
    if (view->view_state == 3 && view->f2D0 >= 0.5f) {
        func_006A9160(obj->player_index);
        if (((Hero *)func_006A9160(obj->player_index))->b2662 != 0) {
            view->f2D0 = 1.0f;
        } else {
            Hero *flag_record = (Hero *)func_006A9160(obj->player_index);
            if (flag_record) flag_record->b2662 = 1;
        }
    } else if (is_multiplayer == 1) {
        Hero *record = (Hero *)func_006A9160(obj->player_index);
        if (view->view_state == 0 && record) {
            s32 set_flag = 0;
            if (record->i25CC == 1 || record->i25CC == 0x1D || record->b2ECE != 0 || record->b2ED0 != 0) set_flag = 1;
            if ((u8)set_flag) {
                Hero *flag_record = (Hero *)func_006A9160(obj->player_index);
                if (flag_record) flag_record->b2662 = 1;
            }
        }
    } else if (view->view_state == 0) {
        Hero *flag_record = (Hero *)func_006A9160(obj->player_index);
        if (flag_record) flag_record->b2662 = 1;
    }
}
