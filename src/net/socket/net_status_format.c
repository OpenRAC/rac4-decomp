/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"
#include "names/resident_data.h"

typedef struct {
    s32 lo;
    s32 hi;
    char *text;
    void (*format)(char *, s32, char *, void *, void *);
} StatusMessage;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 error_code;
    s32 state;
} StatusRecord;

extern void libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern StatusMessage *net_status_find_range(s32 key, StatusMessage *r);

extern StatusMessage *net_status_error_table[];
extern StatusMessage *net_status_detail_table[];
extern StatusMessage *net_status_state_table[];

/* Picks the error, detail or state message that fits the status record and writes it into buf,
   through the entry formatter when it has one. */
void net_status_format(char *buf, s32 size, StatusRecord *status, s32 *details) {
    StatusMessage *entry;
    s32 detail_code;

    entry = 0;
    detail_code = 0;
    if (buf == 0 || size == 0) {
        return;
    }
    switch (status->f28) {
    case 2:
        detail_code = details[0];
        break;
    case 3:
        if (details[0] == 0x12E) {
            detail_code = details[1];
        } else {
            detail_code = details[0];
        }
        break;
    case 4:
        if (details[0] == 0x12E) {
            detail_code = details[1];
        } else {
            detail_code = details[0];
        }
        break;
    }
    if (detail_code != 0 && status->state > 0 && status->state < 4) {
        entry = net_status_find_range(detail_code, net_status_detail_table[0]);
    }
    if (status->error_code != 0) {
        entry = net_status_find_range(status->error_code, net_status_error_table[0]);
    }
    if (entry == 0) {
        entry = net_status_find_range(status->state, net_status_state_table[0]);
    }
    libc_memset(buf, 0, size);
    if (entry != 0) {
        if (entry->format != 0) {
            entry->format(buf, size, entry->text, status, details);
        } else {
            libc_strncpy(buf, entry->text, size);
        }
    }
}
