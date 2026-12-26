#include "common.h"
#include "names/pal/game.h"
#include "names/pal/levels.h"

typedef struct {
    u8 pad00[0x10];
    u32 f10;
} ObjectModel;

typedef struct {
    u8 pad00[0x224];
    s32 f224;
} ObjectData;

typedef struct {
    u8 pad00[0x20];
    u8 state;
    u8 pad21[3];
    ObjectModel *model;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    u32 collision;
    u8 pad9C[0xAC - 0x9C];
    ObjectData *data;
    u8 padB0[0xBC - 0xB0];
    u16 classId;
} Moby;

extern s32 moby_pool_release_pal(void *object);
extern void moby_delete_pal(void *object);

/* Marks a crate broken: clears bit 0 of its flags, sets state 7 and the broken flag, and for
   classes 0x1F7, 0x1F8 and 0x1FA calls one more handler. */
void crate_set_broken(Moby *moby)
{
    ObjectData *data = moby->data;
    u16 classId;

    moby->flags &= ~1;
    moby->collision = moby->model->f10;
    data->f224 = 1;
    moby->state = 7;
    moby_pool_release_pal(moby);

    classId = moby->classId;
    if (classId == 0x1F7 || classId == 0x1F8 || (s16)classId == 0x1FA)
        moby_delete_pal(moby);
}
