#include "common.h"
#include "names/core.h"

/* Calls `snd_send_sync_command_4a` when the pointer at +4 leads to a nonzero word, then returns 1. */
extern void snd_send_sync_command_4a(void);

/* Flushes the sound command queue if the word the record points to is non-zero. Returns 1. */
s32 disc_read_bank_finish(void *step) {
    void *handle;

    handle = *(void **)((u8 *)step + 0x4);
    if (*(s32 *)handle != 0) {
        snd_send_sync_command_4a();
    }
    return 1;
}
