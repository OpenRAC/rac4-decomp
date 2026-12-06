/* cflags: @ee29 -O2 -G8 -fno-strict-aliasing */
#include "common.h"

/* Adapted from OpenRAC/rac3-decomp 5ba01ef347dc45bc973e5e06170416cf52729c35,
 * src/levels/39_multiplayer_menu/Type1.c (func_L39_004CBAA8). */
typedef struct S_004CBAA8_Item { u8 pad[0x8C]; s32 f8C; } S_004CBAA8_Item;
typedef struct S_004CBAA8_Obj {
    u8 pad[0x1C];
    s32 f1C;
    u8 pad20[0x24];
    void (*f44)(struct S_004CBAA8_Obj *, S_004CBAA8_Item *);
} S_004CBAA8_Obj;
struct Type2;
extern S_004CBAA8_Item *func_L00_004F8B28(s32);
extern void func_L00_00507C68(struct Type2 *, struct Type2 *);
extern void func_L00_00507938();

s32 func_L00_005078A8(void *obj_, void *node) {
    S_004CBAA8_Obj *obj = obj_;
    s32 result = 0;
    S_004CBAA8_Item *item = func_L00_004F8B28(obj->f1C);

    if (item != 0) {
        result = 1;
        func_L00_00507C68(obj_, node);
    }
    if (result != 0) {
        item->f8C = 1;
        if (obj->f44 != 0) {
            obj->f44(obj, item);
        }
        func_L00_00507938(item);
    }
    return result;
}
