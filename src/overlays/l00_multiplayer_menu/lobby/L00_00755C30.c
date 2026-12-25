#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern u64 timer_get_ticks(void);
extern u64 func_0012FEB0(u64, u64);
extern void func_0015A028(void);
extern void func_0015A050(void);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void func_L00_0071A010(u8 *arg0, s32 arg1);
extern void mp_web_manager_update(void *arg0);
extern void *mp_menu_manager;
extern u8 D_171D38[];

/* Starts an online request with the given string and waits for it, up to 300000 ms per attempt,
   offering a retry dialog after a failure or timeout. Returns 1 when the menu's success flag was
   set. */
s32 func_L00_00755C30(void *page, s32 login) {
    s32 finished = 0;
    s32 succeeded = 0;
    s32 one;
    s32 timeout_ms;
    s32 start_ms;
    s32 elapsed_ms;
    s32 choice;
    s32 v;
    u8 *menu;
    u8 *obj;
    void *vt;

    func_0015A028();
    menu = D_171D38;
    do {
        start_ms = (s32)func_0012FEB0(timer_get_ticks(), 0x24000);
        func_L00_0071A010(mp_menu_manager, login);
        if (menu[0xBD] != 2) {
            obj = *(u8 **)((u8 *)page + 0xD0);
            vt = *(void **)(obj + 0x58);
            v = func_L00_005C9F50(0x3772);
            (*(void (**)(void *, s32))((u8 *)vt + 0xE8))(*(void **)((u8 *)page + 0xD0), v);
        }
        one = 1;
        if (finished == 0) {
            timeout_ms = 0x493E0;
            do {
                func_0015A050();
                mp_web_manager_update(mp_menu_manager);
                elapsed_ms = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start_ms;
                if (((u8 *)mp_menu_manager)[0x5C] != 0) {
                    finished = 1;
                    succeeded = 1;
                } else {
                    finished = (((u8 *)mp_menu_manager)[0x5D] != 0) ? one : finished;
                }
                finished = (elapsed_ms > timeout_ms) ? one : finished;
            } while (finished == 0);
        }
        if (succeeded == 0) {
            void *o1 = mp_menu_manager;
            s32 k = func_L00_005C9F50(0x2ED6);
            s32 m = func_L00_005C9F50(0x3773);
            choice = mp_menu_show_message_box(o1, k, m, 0x18, 0, 0, 0, 0.6f);
            if (choice == 8) {
                finished = 0;
            }
        }
    } while (finished == 0);
    return succeeded;
}
