#include "common.h"

typedef struct {
    s32 thread;
    s32 left;
    s32 rate;
    s32 alarm;
    s32 active;
} Timer;

/* volatile: the vertical blank and alarm interrupt handlers */
extern volatile Timer D_00173C38;

extern s32 func_00139940(void (*)(void));
extern void func_001599D8(void);
extern s32 func_0012D420(void);
extern s32 func_0012D470(void);

s32 D_0021E0F8 = 0;
s32 D_0021E0E8 = -1;

/* Waits until the word is zero. */
static __inline__ void wait(volatile s32 *busy) /* volatile: the vertical blank and alarm interrupt handlers */
{
    func_0012D420();
    func_0012D470();
    for (; *busy != 0;) {
    }
}

/* Reads the word with the caches in step. */
static __inline__ s32 peek(volatile s32 *word) /* volatile: the vertical blank and alarm interrupt handlers */
{
    func_0012D420();
    func_0012D470();
    return *word;
}

/* Restores the vertical blank handler, waits for the alarm to run out and clears it. */
void func_00161AF8(void)
{
    if (D_0021E0F8 != 0) {
        func_00139940(func_001599D8);
        if (peek(&D_00173C38.active) != 0) {
            wait(&D_00173C38.left);
            D_00173C38.active = 0;
            D_00173C38.rate = 0;
            D_00173C38.left = 0;
            D_00173C38.alarm = 0;
        }
        D_0021E0F8 = 0;
        D_0021E0E8 = -1;
    }
}
