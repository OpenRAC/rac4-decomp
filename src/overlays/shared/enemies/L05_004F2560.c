#include "common.h"
#include "names/levels.h"

extern void func_L00_0066CCE8(void *, s32);
extern s32 func_L01_0056CDB0(u8 *object);
extern void func_L01_0056E7F8(void *arg0);
extern s32 moby_pool_release(void *object);
extern void func_L01_00591BD8(u8 *object, s32 new_state, s32 param);
extern void func_L01_005A8928(u8 *obj);

/* Tears the object down: runs four cleanup calls, hides the linked moby at vars+0x450 and enters
   state 7. */
void func_L05_004F2560(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0xAC);
    u8 *link;
    u8 *link_again;

    func_L01_0056CDB0(moby);
    func_L01_0056E7F8(moby);
    func_L01_005A8928(moby);
    moby_pool_release(moby);
    link = *(u8 **)(vars + 0x450);
    if (link != 0) {
        *(u16 *)(link + 0x34) = *(u16 *)(link + 0x34) | 0x41;
        link_again = *(u8 **)(vars + 0x450);
        *(u16 *)(link_again + 0x34) = *(u16 *)(link_again + 0x34) & 0xEFFF;
        *(s32 *)(*(u8 **)(vars + 0x450) + 0x98) = 0;
        func_L00_0066CCE8(*(u8 **)(vars + 0x450), 1);
    }
    func_L01_00591BD8(moby, 7, 5);
}
