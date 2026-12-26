#include "common.h"
#include "names/core.h"
#include "names/level_00.h"
#include "names/levels.h"

extern char *libc_strcpy(char *, char *);
extern s32 message_time_left;
extern s32 queued_message_time;
extern s32 D_00223194;
extern s32 D_00223198;
extern char mp_current_message_text[];
extern char message_queued_text[];

/* When the current message countdown has run out and another message is queued, makes the queued
   one current. */
void message_show_queued(void) {
    if (message_time_left <= 0) {
        if (queued_message_time != 0) {
            message_time_left = queued_message_time;
            D_00223194 = D_00223198;
            libc_strcpy(mp_current_message_text, message_queued_text);
            message_queued_text[0] = 0;
            D_00223198 = -1;
            queued_message_time = 0;
        }
    }
}
