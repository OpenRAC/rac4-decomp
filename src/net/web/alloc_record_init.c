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
extern char str_cmemory_context_base_cpp[];
extern char str_free_d[];
extern char str_not_set[];

typedef struct {
    s32 f0;
    s32 line;
    s32 size;
    char name[0x24];
    s32 serial_number;
} AllocRecord;

/* Fills an allocation record: stores the two numbers, copies the last 30 characters of the file
   path as its name and gives it a serial number, or -1 for one special name. */
void alloc_record_init(AllocRecord *record, s32 size, s32 line, u8 *file_path) {
    char tail[0x20];
    char *name;

    name = record->name;
    record->line = line;
    record->size = size;
    record->f0 = 0;
    libc_memset(tail, 0, 0x20);
    web_copy_string(tail, file_path + libc_strlen(file_path) - 0x1E, 0x20);
    if (libc_strlen((u8 *)tail) >= 0x20) {
        assert_fail(str_cmemory_context_base_cpp, 0x1DA);
    }
    libc_memset(name, 0, 0x20);
    libc_strncpy(name, tail, 0x1F);
    if (libc_strcmp(name, str_not_set) == 0) {
        assert_fail(str_cmemory_context_base_cpp, 0x1E2);
    }
    if (libc_strcmp(tail, str_free_d) != 0) {
        record->serial_number = alloc_record_serial[0]++;
    } else {
        record->serial_number = -1;
    }
}
