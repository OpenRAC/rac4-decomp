#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct {
    u8 pad0[0x10];
    char name[0x13];
    u8 flags;
    u8 pad24[0x1E0 - 0x24];
} Profile;

extern Profile D_1DFD8D[];
extern void *mp_menu_manager;
extern s32 mp_session;
/* Keep the retail gp-relative load. The strong definition is in src/overlays/l00_multiplayer_menu/lobby/L00_00708EB8.c. */
u8 D_002209E8 __attribute__((weak)) = 1;

extern void *libc_memset(void *, s32, s32);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void func_0070A5F8(void);
extern void func_L00_005C88F8(s32 profile, s32 slot);
extern s32 func_L00_005C9F50(s32 arg0);
extern s32 func_L00_00708D40(void *profile, char *name);
extern void func_L00_007092B0(void);
extern void func_L00_0070D440(void);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern s32 func_L00_00719B80(u8 *, u8 *, u8 *, s32, s32, s32, s32, s32, s32);
extern s32 mp_account_sign_in(u8 *arg0, char *arg1, char *arg2, char *arg3);
extern s32 mp_buddies_request(u8 *p);
extern s32 func_L00_00767A50(u8 *, s32);
extern s32 func_L00_00771028(void *arg0);
extern s32 func_L00_0077C5C8(u8 *arg0);
extern s32 func_L00_0077CCD8(s32 arg0, s32 arg1);

/* Get the profile's name (stored, or typed by the player), then log it in, reporting failures until resolved. */
s32 func_L00_007089A8(s32 index, s32 confirm) {
    char name[0x10];
    char reply[0x10];
    Profile *profile = &D_1DFD8D[index];
    void *context = mp_menu_manager;
    s32 ok = 1;
    s32 done;
    s32 quit;

    libc_memset(name, 0, 0x10);
    if (D_1DFD8D[index].flags & 1) {
        libc_strncpy(name, D_1DFD8D[index].name, 0xF);
    } else {
        do {
            done = 1;
            if (func_L00_00719B80(context, (u8 *)func_L00_005C9F50(0x1183), (u8 *)name, 0, 0x10, 0, 0, 0, 1) == 2 ||
                libc_strlen((u8 *)name) == 0) {
                if (mp_menu_show_message_box(context, 0, func_L00_005C9F50(0x1B9E), 0x14, 0, 0, 0, 0.6f) == 0x10) {
                    ok = 0;
                } else {
                    done = 0;
                }
            }
        } while (done == 0);
    }
    if (ok != 0) {
        char *out = reply;

        do {
            quit = 1;
            ok = mp_account_sign_in(*(u8 **)(mp_session + 0x34), (char *)profile, name, out);
            if (ok != 0) {
                u8 *menu = (u8 *)mp_session;

                func_L00_0077C5C8(*(u8 **)(menu + 0x68));
                func_L00_0077CCD8(*(s32 *)(menu + 0x68), 0xA);
                func_L00_00767A50(*(u8 **)(menu + 0x3C), 1);
                mp_buddies_request(*(u8 **)(menu + 0x38));
                func_L00_00771028(*(void **)(menu + 0x4C));
                func_L00_007092B0();
                func_0070A5F8();
                func_L00_0070D440();
                func_L00_005C88F8(index, 0);
            } else if (D_002209E8 != 0) {
                switch (*(s32 *)(*(u8 **)((u8 *)mp_session + 0x34) + 0x68)) {
                case -0x3E6:
                    mp_menu_show_message_box(context, 0, func_L00_005C9F50(0x12D5), 4, 0, 0, 0, 0.6f);
                    if (confirm != 0 &&
                        mp_menu_show_message_box(context, 0, func_L00_005C9F50(0xF61), 3, 0, 0, 0, 0.6f) == 1) {
                        if (func_L00_00708D40(profile, name) != 0) {
                            quit = 0;
                        }
                    }
                    break;
                case -0x3E5:
                    mp_menu_show_message_box(context, 0, func_L00_005C9F50(0x12D6), 4, 0, 0, 0, 0.6f);
                    break;
                case -0x3D2:
                    mp_menu_show_message_box(context, 0, func_L00_005C9F50(0x1CA9), 4, 0, 0, 0, 0.6f);
                    break;
                default: {
                    s32 title = func_L00_005C9F50(0x2ED6);

                    mp_menu_show_message_box(context, title, func_L00_005C9F50(0x12CF), 4, 0, 0, 0, 0.6f);
                    break;
                }
                }
            }
        } while (quit == 0);
    }
    return ok;
}
