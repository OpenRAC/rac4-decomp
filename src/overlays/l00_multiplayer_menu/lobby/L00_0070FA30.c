#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern s32 libc_sprintf(s8 *arg0, s8 *arg1, ...);
extern s32 func_0011D9A8(void *p, const char *fmt, ...);
extern s32 func_L00_005C9F50(s32);
extern s32 func_L00_00709AC8(void *);
extern void func_L00_0070ECA8(s32, s32);
extern s32 mp_menu_show_message_box(void *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4, s32 arg5, s32 arg6, f32 arg7);
extern void func_L00_00719EE8(void);
extern char D_00220B30[];
extern s32 D_00220BD8[];
extern void *mp_menu_manager;
extern s32 mp_session;
extern s32 mp_lobby_slots[];
extern s32 D_003F41D4[];
s32 mp_lobby_id = 0;
u8 D_00220B0A = 0;

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char fC[0xF];
    char f1B[0x185];
} Type1;

/* Handles a lobby invitation: asks the player to accept it and, if already in another lobby,
   answers with our name. Returns the menu action code. */
s32 func_L00_0070FA30(s32 event, Type1 *message) {
    u8 sp[0x2A0];
    s32 sp2A0;
    u8 *rec;
    s32 temp_a0;
    s32 temp_a1;
    s32 temp_a3;
    s32 temp_s2;
    s32 temp_s3;
    s32 var_v0;

    temp_s3 = (s32)mp_menu_manager;
    temp_a3 = *(s32 *)((u8 *)mp_session + 0x34);
    if (event == 1) {
        if (func_0011D9A8(message->f1B, D_00220B30, &sp2A0, temp_a3) == 1) {
            temp_s2 = message->f8;
            libc_sprintf((s8 *)sp, (s8 *)func_L00_005C9F50(0x340A), message->fC);
            if (mp_menu_show_message_box((void *)temp_s3, func_L00_005C9F50(0x33FE), (s32)sp, 3, (s32)func_L00_00719EE8, 0, 0, 0.6f) == 1) {
                func_L00_0070ECA8(temp_s2, sp2A0);
                D_00220B0A = 0;
                return 2;
            }
            D_00220B0A = 0;
            return 2;
        }
        D_00220B0A = 0;
        return 2;
    }
    if (event == 0) {
        return 1;
    }
    temp_a1 = mp_lobby_slots[0];
    var_v0 = 1;
    if (~temp_a1 == 0) {
        var_v0 = 0;
    }
    if (var_v0 != 0) {
        temp_a0 = message->f8;
        if (temp_a0 != temp_a1) {
            rec = sp + 0x100;
            *(s32 *)(sp + 0x108) = temp_a0;
            *(s32 *)(sp + 0x100) = D_003F41D4[0];
            *(s32 *)(sp + 0x104) = 1;
            libc_sprintf((s8 *)(sp + 0x11B), (s8 *)D_00220BD8, mp_lobby_id, temp_a3 + 4);
            func_L00_00709AC8(rec);
        }
        return 2;
    }
    if (D_00220B0A != 0) {
        return 1;
    }
    D_00220B0A = 1;
    return 0;
}
