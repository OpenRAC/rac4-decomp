#include "common.h"
#include "names/levels.h"

extern void func_L00_005DD4A0(void *);
extern void *func_L00_005FE7C0(s32);
extern void *guber_node_free(void *arg0);

// Create an object through the class vtable of arg0, reset its fields, then notify.
void func_L01_006B3FE8(s32 arg0) {
    u8 *obj;

    obj = (*(u8 *(**)(s32))((u8 *)func_L00_005FE7C0(arg0) + 4))(arg0);
    if (obj != 0) {
        *(s32 *)(obj + 0x18) = 0;
        guber_node_free(obj);
        obj[0x2C] = 0;
        *(s32 *)(obj + 0x30) = 0;
        *(s32 *)(obj + 0x34) = -1;
        *(s32 *)(obj + 0x48) = -1;
        *(s32 *)(obj + 0x38) = -1;
        *(s32 *)(obj + 0x44) = -1;
        *(s32 *)(obj + 0x3C) = -1;
        *(s32 *)(obj + 0x40) = -1;
        obj[0x50] = 0;
        obj[0x51] = 1;
        *(s32 *)(obj + 0x4C) = -1;
    }
    func_L00_005DD4A0((void *)arg0);
}
