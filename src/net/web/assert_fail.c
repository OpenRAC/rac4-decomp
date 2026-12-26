/* cflags: @ee296 -Os -G0 -mno-split-addresses */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct AssertHandler AssertHandler;
typedef struct AssertHandlerVtable {
    u8 pad0[0x80];
    s32 (*report_assert)(AssertHandler *, char *);
} AssertHandlerVtable;
struct AssertHandler {
    AssertHandlerVtable *vtable;
};

extern s32 assert_has_failed;
extern char assert_message_buffer[];
extern char str_file_line[];
extern char assert_report_opening_rule[];
extern char str_assert_file_line[];
extern char assert_report_closing_rule[];
extern void libc_strncpy(char *, char *, s32);
extern void libc_printf(char *, ...);
extern void libc_sprintf(char *, char *, ...);
extern AssertHandler *web_get_renderer(void);
extern void path_strip_directories(char *);

/* Assertion failure: formats the source file name and line `line` and passes the message to the
   error handler object. Without a handler it prints the message; it loops forever unless the
   handler returns nonzero. */
void assert_fail(char *file_path, s32 line) {
    char file_name[256];
    AssertHandler *handler;

    assert_has_failed = 1;
    libc_strncpy(file_name, file_path, 0xFF);
    path_strip_directories(file_name);
    libc_sprintf(assert_message_buffer, str_file_line, file_name, line);
    handler = web_get_renderer();
    if (handler != NULL) {
        if (handler->vtable->report_assert(handler, assert_message_buffer) != 0) {
            return;
        }
        while (1) {
        }
    }
    libc_printf(assert_report_opening_rule);
    libc_printf(str_assert_file_line, file_name, line);
    libc_printf(assert_report_closing_rule);
    while (1) {
    }
}
