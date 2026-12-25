#include "common.h"
#include "names/game.h"
#include "names/level_01.h"

typedef struct {
    u8 pad0[0x70];
    s32 x70;
} Arena;

extern Arena scripted_scene;
extern u8 draw_callbacks;
extern void callback_list_append(void *, void (*)(void *), void *);

extern void func_L00_00687A30(void);
extern void func_L01_0052E4F0(void);
extern void func_L01_0052E508(void);
extern void func_L01_0052E6F8(void);
extern void func_L01_0052E728(void);
extern void func_L01_0052E778(void);
extern void func_L01_0052E790(void);
extern void func_L01_0052EA10(void);
extern void func_L01_0052FF30(void);
extern void func_L01_00530000(void);
extern void func_L01_0052F490(void);
extern void func_L01_00530258(void *);

/* Runs the handler of the current state of `scripted_scene` (+0x70); state 100 queues
   func_L01_00530258 on `draw_callbacks`. */
void func_L01_0052CD90(void)
{
    switch (scripted_scene.x70) {
    case 0:
        func_L00_00687A30();
        break;
    case 3:
        func_L01_0052E4F0();
        break;
    case 4:
        func_L01_0052E508();
        break;
    case 5:
        func_L01_0052E6F8();
        break;
    case 6:
        func_L01_0052E728();
        break;
    case 7:
        func_L01_0052E778();
        break;
    case 8:
        func_L01_0052E790();
        break;
    case 14:
        func_L01_0052EA10();
        break;
    case 17:
        func_L01_0052FF30();
        break;
    case 11:
        func_L01_00530000();
        break;
    case 1:
        func_L01_0052F490();
        break;
    case 100:
        callback_list_append(&draw_callbacks, func_L01_00530258, 0);
        break;
    }
}
