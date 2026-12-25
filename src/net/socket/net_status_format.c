/* cflags: @ee296 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/net.h"

typedef struct {
    s32 lo;
    s32 hi;
    char *f8;
    void (*fC)(char *, s32, char *, void *, void *);
} R_10;

typedef struct {
    u8 pad0[0x28];
    s32 f28;
    s32 f2C;
    s32 f30;
} Arg2;

extern void libc_memset(void *, s32, s32);
extern char *libc_strncpy(char *, char *, s32);
extern R_10 *net_status_find_range(s32 key, R_10 *r);

extern R_10 *D_00165F80[];
extern R_10 *D_00165F84[];
extern R_10 *D_00165F88[];

/* Picks the error, detail or state message that fits the status record and writes it into buf,
   through the entry formatter when it has one. */
void net_status_format(char *buf, s32 size, Arg2 *status, s32 *details) {
    R_10 *entry;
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
    if (detail_code != 0 && status->f30 > 0 && status->f30 < 4) {
        entry = net_status_find_range(detail_code, D_00165F84[0]);
    }
    if (status->f2C != 0) {
        entry = net_status_find_range(status->f2C, D_00165F80[0]);
    }
    if (entry == 0) {
        entry = net_status_find_range(status->f30, D_00165F88[0]);
    }
    libc_memset(buf, 0, size);
    if (entry != 0) {
        if (entry->fC != 0) {
            entry->fC(buf, size, entry->f8, status, details);
        } else {
            libc_strncpy(buf, entry->f8, size);
        }
    }
}
