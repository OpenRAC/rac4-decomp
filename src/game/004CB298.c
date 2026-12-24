#include "common.h"

typedef struct {
    char c[8];
} Name;

typedef struct {
    s32 time;
    s32 score;
    s32 level;
    s32 count;
    Name name;
    s32 kind;
    s32 pad1C;
} SlotInfo;

typedef struct {
    u8 pad00[0x34];
    SlotInfo slots[13];
    u8 pad1D4[0x10];
    s32 ready;
} Card;

typedef struct {
    s32 score;
    u8 pad04[0x22];
    u8 level;
} Progress;

extern Card D_00171948;
extern Progress D_00171B40;
extern s32 D_0030E9D8[];
extern s32 D_0021DE10[1];
extern s32 D_0021DE70[1];
extern s32 D_0021DD28[1];
extern Name D_0021DA40;

extern s32 func_00465C08(void);

/* Copies a name. */
static __inline__ void copy_name(Name *to, const Name *from) { *to = *from; }

/* When the save is confirmed, fills the selected slot's summary. */
s32 func_004CB298(void)
{
    s32 answer = func_00465C08();

    if (answer == 1) {
        s32 index = D_0030E9D8[1];
        D_00171948.ready = answer;
        D_00171948.slots[index].score = D_00171B40.score;
        D_00171948.slots[index].time = D_0021DE10[0];
        D_00171948.slots[index].count = D_0021DE70[0];
        copy_name(&D_00171948.slots[index].name, &D_0021DA40);
        D_00171948.slots[index].level = D_00171B40.level;
        D_00171948.slots[index].kind = D_0021DD28[0];
    }
    return 0;
}
