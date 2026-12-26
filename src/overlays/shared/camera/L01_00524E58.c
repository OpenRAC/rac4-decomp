#include "common.h"
#include "names/level_01.h"
#include "names/resident_data.h"
typedef struct { u8 pad[0x94]; s32 player_index; } Camera;
typedef struct { u8 pad[0x86]; s16 kind; } B;
typedef struct { u8 pad[0xFC]; s32 f; } Sub;
typedef struct { u8 pad[0x150]; Sub sub; u8 pad2[0x468 - 0x150 - 0x100]; s32 g; u8 pad3[0x470 - 0x46C]; } Slot;
extern s32 game_state;
extern s32 D_00222B84;
extern Slot cameras[];
/* When the game state is 0, the camera's word at +0x24C is 0x20 and the id of the second
   argument is 0, returns 1, also setting the camera's word at +0x468 if D_00222B84 is below 2. */
s32 func_L01_00524E58(Camera *a, B *b)
{
    Slot *camera = &cameras[a->player_index];
    Sub *q = &camera->sub;
    if (game_state == 0 && q->f == 0x20 && b->kind == 0) {
        if (D_00222B84 < 2) {
            camera->g = 1;
        }
        return 1;
    }
    return 0;
}
