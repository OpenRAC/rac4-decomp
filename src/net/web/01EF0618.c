/* cflags: @ee296 -O2 -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

extern void libc_memset(void *, s32, s32);
extern s32 libc_strcmp(const char *, const char *);
extern s32 libc_strlen(u8 *);
extern char *libc_strncpy(char *, char *, s32);
extern void *web_copy_string(void *, const void *, s32);
extern void assert_fail(char *arg0, s32 arg1);
extern s32 alloc_record_serial[];
extern char D_0019C540[];
extern char D_0019C570[];
extern char D_0019C580[];

typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    char name[0x24];
    s32 f30;
} E_01EF0618;

/* Fills an allocation record: stores the two numbers, copies the last 30 characters of the file
   path as its name and gives it a serial number, or -1 for one special name. */
void func_01EF0618(E_01EF0618 *record, s32 size, s32 line, u8 *file_path) {
    char tail[0x20];
    char *name;

    name = record->name;
    record->f4 = line;
    record->f8 = size;
    record->f0 = 0;
    libc_memset(tail, 0, 0x20);
    web_copy_string(tail, file_path + libc_strlen(file_path) - 0x1E, 0x20);
    if (libc_strlen((u8 *)tail) >= 0x20) {
        assert_fail(D_0019C540, 0x1DA);
    }
    libc_memset(name, 0, 0x20);
    libc_strncpy(name, tail, 0x1F);
    if (libc_strcmp(name, D_0019C580) == 0) {
        assert_fail(D_0019C540, 0x1E2);
    }
    if (libc_strcmp(tail, D_0019C570) != 0) {
        record->f30 = alloc_record_serial[0]++;
    } else {
        record->f30 = -1;
    }
}
