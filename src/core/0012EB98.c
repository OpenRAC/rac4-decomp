/* cflags: @ee29 -O2 -G0 */
#include "common.h"
#include "names/core.h"
#include "names/resident_data.h"

int disable_interrupts(void);
int enable_interrupts(void);
typedef struct AlarmCancelEntry {
    struct AlarmCancelEntry *next;
    volatile s32 id; /* volatile: the alarm handler, from the timer interrupt */
    void *handler;
    void *argument;
} AlarmCancelEntry;
extern AlarmCancelEntry *alarm_free_list;
extern s32 disable_interrupts();
extern s32 enable_interrupts();
extern s32 func_0012E548();

/* alarm_cancel: Check the tag in handle, release the timer and recycle the alarm. Return zero
 * or 0x80008002 for a bad handle. */
s32 func_0012EB98(s32 handle) {
    AlarmCancelEntry *alarm;
    s32 restoreInterrupts;

    alarm = (AlarmCancelEntry *)(((u32)handle >> 8) << 4);
    restoreInterrupts = disable_interrupts();
    if (handle < 0 || ((handle ^ alarm->id) & 0xFF) != 0) {
        if (restoreInterrupts)
            enable_interrupts();
        return 0x80008002;
    }
    func_0012E548(alarm->id);
    alarm->next = alarm_free_list;
    alarm_free_list = alarm;
    alarm->id = 0;
    if (restoreInterrupts)
        enable_interrupts();
    return 0;
}
