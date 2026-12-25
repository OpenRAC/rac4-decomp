#include "common.h"
#include "names/core.h"

void usb_input_init(s32, s32, s32, void *);
void func_00154BA8(void);
extern s32 func_00159C30[];

// Initializes something and returns 1
s32 func_00460288(void) {
    usb_input_init(1, 0, 0x3B, func_00159C30);
    func_00154BA8();
    return 1;
}
