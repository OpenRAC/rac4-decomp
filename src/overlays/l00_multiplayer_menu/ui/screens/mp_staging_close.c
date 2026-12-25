/* cflags: -O2 -G8 */
#include "common.h"
#include "names/levels.h"

void *func_L00_0070A0C8(void *value);
void *func_L00_0070A138(void *value);
void func_L00_0071B478(void *object);
void func_L00_0071BE80(s32 object);
extern s8 D_00220A20;
extern s8 D_00220A21;

/* Closes the staging screen: clears the menu flags, restores the saved settings of the shared
   text entry widget and runs the common page shutdown. */
void mp_staging_close(void *screen)
{
    u8 *screen_bytes = (u8 *)screen;
    void *text_entry;

    func_L00_0070A0C8(0);
    func_L00_0070A138(0);
    D_00220A21 = 0;
    D_00220A20 = 0;
    text_entry = *(void **)(screen_bytes + 0x740);
    (*(s32 (**)(void *))(*(u8 **)((u8 *)text_entry + 0x58) + 0x140))(text_entry);
    {
        u8 value = screen_bytes[0x744];
        (*(u8 **)(screen_bytes + 0x740))[0xA8] = value;
    }
    {
        u8 value = screen_bytes[0x745];
        (*(u8 **)(screen_bytes + 0x740))[0xA9] = value;
    }
    *(s32 *)(*(u8 **)(screen_bytes + 0x740) + 0x250) = *(s32 *)(screen_bytes + 0x748);
    *(s32 *)(*(u8 **)(screen_bytes + 0x740) + 0x254) = *(s32 *)(screen_bytes + 0x74C);
    func_L00_0071B478(screen);
    func_L00_0071BE80((s32)screen);
}
