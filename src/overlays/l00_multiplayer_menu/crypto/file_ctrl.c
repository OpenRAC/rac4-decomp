/* cflags: @ee29 @eeas -O2 -G8 -fno-strict-aliasing */
/* Ported by hdglifezach/openrac-deadlocked 2c4b3138 (decomp/matched) from rac3-decomp's func_L39_005001E8 (src/levels/39_multiplayer_menu/L39_005000E0.c at fbb91ce4), with this game's names and offsets. */
#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

typedef struct S_005000F8 {
    s32 pad0[3];
    s32 f0C;
    s32 f10;
    s32 pad14[2];
    s32 f1C;
    s32 f20;
} S_005000F8;

/* OpenSSL BIO file_ctrl (crypto/bio/bss_file.c): seek, eof, tell, set/get file pointer, set filename
   (the fopen mode chain), get/set close, flush. */
extern s32 libc_fseek(s32, long, s32);
extern s32 libc_ftell(s32);
extern s32 libc_fopen(s32, s32);
extern s32 libc_fflush(s32);
extern s32 *libc_errno_ptr(void);
extern void ERR_put_error(s32, s32, s32, s32, s32);
extern void err_add_error_data(s32, void *, s32, void *, s32, void *);

typedef struct T3_005001E8 {
    u16 h;
    u8 b;
} T3_005001E8;

extern T3_005001E8 file_mode_append_read[];
extern u16 file_mode_append_only[];
extern T3_005001E8 file_mode_read_write[];
extern u16 file_mode_write_only[];
extern u16 file_mode_read_only[];
extern u8 str_fopen[];
extern u8 file_open_error_separator[];
extern u8 file_open_error_suffix[];

typedef struct FileStream {
    s32 pad0[3];
    s32 is_initialized;
    s32 close_flag;
    s32 pad14[2];
    s32 f1C;
    s32 file;
} FileStream;

/* Control function of the file stream: seek, end-of-file, tell, set or get the file, open by
   name with a mode built from the flags, get or set the close flag, and flush. */
s32 file_ctrl(FileStream *bio, s32 cmd, long flags, s32 *arg) {
    s32 ret;
    s32 file;
    s32 v;
    T3_005001E8 mode;
    s32 args[2];

    ret = 1;
    file = bio->file;
    switch (cmd) {
    case 1:
    case 128:
        v = libc_fseek(file, flags, 0);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 2:
        {
            unsigned long fl = *(u16 *)(file + 0xC);
            ret = (fl & 0x20) >> 5;
        }
        break;
    case 3:
    case 133:
        ret = libc_ftell(file);
        break;
    case 106:
        file_free((S_005000F8 *)bio);
        bio->close_flag = flags & 1 ? 1 : 0;
        bio->file = (s32)arg;
        bio->is_initialized = 1;
        break;
    case 108:
        if (flags & 8) {
            if (flags & 2) {
                mode.h = file_mode_append_read[0].h;
                mode.b = file_mode_append_read[0].b;
            } else {
                mode.h = file_mode_append_only[0];
            }
        } else if ((flags & 2) && (flags & 4)) {
            mode.h = file_mode_read_write[0].h;
            mode.b = file_mode_read_write[0].b;
        } else if (flags & 4) {
            mode.h = file_mode_write_only[0];
        } else if (flags & 2) {
            mode.h = file_mode_read_only[0];
        } else {
            ERR_put_error(0x20, 0x6E, 0x64, 0, 0);
            ret = 0;
            break;
        }
        args[0] = (s32)arg;
        args[1] = (s32)&mode;
        if (0) {
    case 136:
            args[0] = arg[0];
            args[1] = arg[1];
        }
        file_free((S_005000F8 *)bio);
        bio->close_flag = flags & 1 ? 1 : 0;
        file = libc_fopen(args[0], args[1]);
        if (file == 0) {
            ret = 0;
            ERR_put_error(2, 1, *libc_errno_ptr(), 0, 0);
            err_add_error_data(5, str_fopen, args[0], file_open_error_separator, args[1], file_open_error_suffix);
            ERR_put_error(0x20, 0x6E, 0x802, 0, 0);
            break;
        }
        bio->file = file;
        bio->is_initialized = 1;
        break;
    case 107:
        if (arg != 0) {
            *arg = file;
        }
        break;
    case 8:
        ret = bio->close_flag;
        break;
    case 9:
        bio->close_flag = flags & 1 ? 1 : 0;
        break;
    case 11:
        v = libc_fflush(bio->file);
        if (v != 0) {
            ret = -1;
        }
        break;
    case 12:
        ret = 1;
        break;
    case 4:
    default:
        ret = 0;
        break;
    }
    return ret;
}
