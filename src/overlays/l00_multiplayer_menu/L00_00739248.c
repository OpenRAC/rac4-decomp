#include "common.h"

typedef struct Item Item;

typedef struct {
    u8 pad0[0x64];
    void (*f64)(Item *, u32);
} ItemOps;

struct Item {
    u8 pad0[0x58];
    ItemOps *f58;
};

typedef struct {
    u8 pad0[0xC4];
    Item *fC4[8];
    u8 padE4[0x2EC - 0xE4];
    u8 f2EC[8];
} Menu;

extern s32 func_L00_00764D50(void);
extern s32 func_L00_00764D58(s32);

/* Colours every item of the menu by whether its option is on. */
void func_L00_00739248(Menu *menu) {
    s32 i;

    for (i = 0; i < func_L00_00764D50(); i++) {
        Item **item = &menu->fC4[i];

        (*item)->f58->f64(*item, menu->f2EC[func_L00_00764D58(i)] ? 0x70B6AB9E : 0x80404040);
    }
}
