/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_00500680 (src/levels/39_multiplayer_menu/L39_005004F8.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/game.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct DescriptorStream {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 f14;
    s32 pad18;
    s32 f1C;
} DescriptorStream;

typedef struct S_00500680 {
    char *name;
    char *desc;
    s32 flags;
} S_00500680;

s32 file_lseek(s32, s32, s32);
s32 sceOpen(char *, s32);
void ERR_put_error(s32, s32, s32, s32, s32);
extern char str_sce_creat_sce_rdwr[] __attribute__((aligned(8)));
extern char team_scoreboard_rebuild_if_changed[] __attribute__((aligned(8)));
extern char str_sce_rdwr[] __attribute__((aligned(8)));
extern char str_sce_wronly[] __attribute__((aligned(8)));
extern char str_sce_creat_sce_trunc_sce_wronly[] __attribute__((aligned(8)));
extern char str_sce_rdonly[] __attribute__((aligned(8)));

/* Control function of the descriptor stream: seek and tell, set or get the descriptor, open a
   file by name with a mode built from the flags, and get or set the close flag. */
s32 fd_ctrl(void *bio, s32 cmd, s64 num, s32 *ptr) {
    s32 *p = bio;
    s32 result = 1;
    s32 fd;
    s32 flags;
    char mode_text[64] __attribute__((aligned(8)));
    S_00500680 open_args;

    switch (cmd) {
    case 1:
        num = 0;
    case 128:
        if (file_lseek(p[7], num, 0) != num) {
            result = -1;
        }
        break;
    case 3:
    case 133:
        result = file_lseek(p[7], 0, 1);
        break;
    case 108:
        if (num & 8) {
            if (num & 2) {
                flags = 0x203;
                __builtin_memcpy(mode_text, str_sce_creat_sce_rdwr, 21);
            } else {
                flags = 0x202;
                __builtin_memcpy(mode_text, team_scoreboard_rebuild_if_changed, 23);
            }
        } else if ((num & 6) == 6) {
            flags = 3;
            __builtin_memcpy(mode_text, str_sce_rdwr, 9);
        } else if (num & 4) {
            __builtin_memcpy(mode_text, str_sce_wronly, 11);
            flags = 0x602;
            __builtin_memcpy(mode_text, str_sce_creat_sce_trunc_sce_wronly, 35);
        } else if (!(num & 2)) {
            ERR_put_error(0x20, 0x6E, 0x64, 0, 0);
            result = 0;
            break;
        } else {
            flags = 1;
            __builtin_memcpy(mode_text, str_sce_rdonly, 11);
        }
        open_args.flags = flags;
        open_args.name = (char *)ptr;
        open_args.desc = mode_text;
        goto do_open;
    case 104:
        fd_free((DescriptorStream *)p);
        p[7] = *ptr;
        p[4] = (num & 1) ? 1 : 0;
        p[3] = 1;
        break;
    case 105:
        if (p[3] == 0) {
            result = -1;
        } else {
            if (ptr != 0) {
                *ptr = p[7];
            }
            result = p[7];
        }
        break;
    case 136:
        open_args.name = ((S_00500680 *)ptr)->name;
        open_args.desc = ((S_00500680 *)ptr)->desc;
    do_open:
        fd_free((DescriptorStream *)p);
        p[7] = *ptr;
        p[4] = (num & 1) ? 1 : 0;
        fd = sceOpen(open_args.name, open_args.flags);
        if (fd < 0) {
            result = 0;
            break;
        }
        p[7] = fd;
        p[3] = 1;
        break;
    case 8:
        result = p[4];
        break;
    case 9:
        p[4] = (num & 1) ? 1 : 0;
        break;
    case 11:
    case 12:
        result = 1;
        break;
    case 2:
    case 106:
        break;
    case 4:
    case 5:
    case 6:
    case 7:
    default:
        result = 0;
        break;
    }
    return result;
}
