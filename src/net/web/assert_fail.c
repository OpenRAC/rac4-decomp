/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct Obj_01F0C090 Obj_01F0C090;
typedef struct VT_01F0C090 {
    u8 pad0[0x80];
    s32 (*f80)(Obj_01F0C090 *, char *);
} VT_01F0C090;
struct Obj_01F0C090 {
    VT_01F0C090 *vt;
};

extern s32 D_0016E678;
extern char D_0016F5A8[];
extern char D_0019E838[];
extern char D_0019E850[];
extern char D_0019E880[];
extern char D_0019E8A0[];
extern void libc_strncpy(char *, char *, s32);
extern void libc_printf(char *, ...);
extern void libc_sprintf(char *, char *, ...);
extern Obj_01F0C090 *func_01EEE1FC(void);
extern void path_strip_directories(char *);

/* Assertion failure: formats the source file name and line `line` and passes the message to the
   error handler object. Without a handler it prints the message; it loops forever unless the
   handler returns nonzero. */
void assert_fail(char *file_path, s32 line) {
    char file_name[256];
    Obj_01F0C090 *handler;

    D_0016E678 = 1;
    libc_strncpy(file_name, file_path, 0xFF);
    path_strip_directories(file_name);
    libc_sprintf(D_0016F5A8, D_0019E838, file_name, line);
    handler = func_01EEE1FC();
    if (handler != NULL) {
        if (handler->vt->f80(handler, D_0016F5A8) != 0) {
            return;
        }
        while (1) {
        }
    }
    libc_printf(D_0019E850);
    libc_printf(D_0019E880, file_name, line);
    libc_printf(D_0019E8A0);
    while (1) {
    }
}
