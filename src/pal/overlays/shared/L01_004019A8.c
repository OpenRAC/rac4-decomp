#include "common.h"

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
    u32 f98;
    u8 pad9C[0xAC - 0x9C];
    ObjectData *data;
    u8 padB0[0xBC - 0xB0];
    u16 classId;
} Moby;

extern s32 func_L01_0058CDE8(void *object);
extern void func_0046C6B0(void *object);

/* Switch the object to state 7 and remove specific object classes. */
void func_L01_004019A8(Moby *moby)
{
    ObjectData *data = moby->data;
    u16 classId;

    moby->flags &= ~1;
    moby->f98 = moby->model->f10;
    data->f224 = 1;
    moby->state = 7;
    func_L01_0058CDE8(moby);

    classId = moby->classId;
    if (classId == 0x1F7 || classId == 0x1F8 || (s16)classId == 0x1FA)
        func_0046C6B0(moby);
}
