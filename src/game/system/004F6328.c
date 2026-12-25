/* cflags: -mno-split-addresses */
#include "common.h"
#include "names/game_data.h"

extern void func_00436C40(void);
extern void func_00436C48(void);
extern void func_00470870(u32);
extern s32 func_004F4D28(void);
extern u32 moby_array;
extern u32 moby_list_start;
extern u8 D_00221F48[];

/* Level change update: animates the objects, advances the scene and returns whether it has
   finished. */
s32 func_004F6328(void)
{
    u32 moby_address;
    s32 result;
    s32 finished;

    for (moby_address = moby_array; moby_address < moby_list_start; moby_address += 0x100) {
        func_00470870(moby_address);
    }
    result = func_004F4D28();
    D_00221F48[0] = result;
    finished = (u8)result != 0;
    func_00436C40();
    func_00436C48();
    return finished;
}
