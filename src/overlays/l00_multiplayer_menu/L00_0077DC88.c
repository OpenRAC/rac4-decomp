#include "common.h"

typedef struct {
    u8 flags;
    u8 pad01[0xDB];
    char text[5];
} InputReport;

typedef struct {
    s32 count;
    u32 keys[5];
} Pending;
extern Pending D_L00_003B1720;

/* Adds the queued key presses to an input report: modifier keys set flags, others are appended as text. */
char *func_L00_0077DC88(InputReport *report) {
    s32 remaining;
    s32 length = 0;
    for (remaining = 0; remaining < 5; remaining++) {
        u32 key = D_L00_003B1720.keys[remaining];
        if ((u32)key & 0x80000000u) {
            if ((u32)key == 0x80000052u) {
                report->flags |= 0x81;
            } else if ((u32)key == 0x80000051u) {
                report->flags |= 0x82;
            } else if ((u32)key == 0x80000050u) {
                report->flags |= 0x83;
            } else if ((u32)key == 0x8000004Fu) {
                report->flags |= 0x84;
            } else if ((u32)key == 0x8000004Au) {
                report->flags |= 0x85;
            } else if ((u32)key == 0x8000004Du) {
                report->flags |= 0x86;
            } else if ((u32)key == 0x8000004Cu) {
                report->flags |= 0x87;
            }
        } else if (key == 8) {
            report->flags |= 0x89;
        } else if (key == 10) {
            report->flags |= 0x88;
        } else {
            report->text[length++] = key;
        }
    }

    if (D_L00_003B1720.count < 5) {
        report->text[D_L00_003B1720.count] = '\0';
    }
    return report->text;
}
