/* cflags: @ee29 -O2 -G0 */
#include "common.h"

int func_0012D420(void);
int func_0012D470(void);
typedef struct AlarmCancelEntry {
    struct AlarmCancelEntry *next;
    volatile s32 id; /* volatile: the alarm handler, from the timer interrupt */
    void *handler;
    void *argument;
} AlarmCancelEntry;
extern AlarmCancelEntry *D_001ACE00;
extern s32 func_0012D420();
extern s32 func_0012D470();
extern s32 func_0012E548();

/* alarm_cancel: Check the tag in handle, release the timer and recycle the alarm. Return zero
 * or 0x80008002 for a bad handle. */
s32 func_0012EB98(s32 handle) {
    AlarmCancelEntry *alarm;
    s32 restoreInterrupts;

    alarm = (AlarmCancelEntry *)(((u32)handle >> 8) << 4);
    restoreInterrupts = func_0012D420();
    if (handle < 0 || ((handle ^ alarm->id) & 0xFF) != 0) {
        if (restoreInterrupts)
            func_0012D470();
        return 0x80008002;
    }
    func_0012E548(alarm->id);
    alarm->next = D_001ACE00;
    D_001ACE00 = alarm;
    alarm->id = 0;
    if (restoreInterrupts)
        func_0012D470();
    return 0;
}
