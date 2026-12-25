#include "common.h"
#include "pal/object_callback.h"
#include "names/pal/game.h"
#include "names/pal/level_01.h"

typedef struct {
    u8 pad0[0x70];
    s32 x70;
} Arena;

extern Arena scripted_scene;
extern PalObjectCallbackNode *draw_callbacks;

extern void func_L00_00687A30(void);
extern s32 func_L01_005309D0(void);
extern s32 func_L01_0052E508(void);
extern void func_L01_0052E6F8(void);
extern void func_L01_00530C08(void);
extern s32 func_L01_0052E778(void);
extern void func_L01_00530C70(void);
extern s32 func_L01_0052EA10(void);
extern void func_L01_0052FF30(void);
extern void func_L01_00530000(void);
extern void func_L01_00531970(void);
extern void func_L01_00532768(void *);

/* Runs the handler of the current state of `scripted_scene` (+0x70); state 100 queues
   func_L01_00532768 on `draw_callbacks` */
void func_L01_0052F250(void)
{
    switch (scripted_scene.x70) {
    case 0:
        func_L00_00687A30();
        break;
    case 3:
        func_L01_005309D0();
        break;
    case 4:
        func_L01_0052E508();
        break;
    case 5:
        func_L01_0052E6F8();
        break;
    case 6:
        func_L01_00530C08();
        break;
    case 7:
        func_L01_0052E778();
        break;
    case 8:
        func_L01_00530C70();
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
        func_L01_00531970();
        break;
    case 100:
        callback_list_append(&draw_callbacks, func_L01_00532768, 0);
        break;
    }
}
