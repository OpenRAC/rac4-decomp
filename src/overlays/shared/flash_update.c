#include "common.h"
#include "names/levels.h"

typedef struct FlashMoby FlashMoby;

typedef struct {
    u8 pad0[0xC];
    s16 lifetime_frames;
    u8 visible_flag;
    u8 blink_timer;
} FlashData;

struct FlashMoby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x49];
    u16 f6A;
    u8 pad6C[0x40];
    FlashData *fAC;
    u8 padB0[0x8];
    FlashMoby *fB8;
};

extern void func_L00_005B0038(void *, void *, s32);
extern s32 func_L00_005BCA18(void *);
extern void func_L00_005DD4A0(void *);
extern s32 func_L00_005E60D0(s32, s32);
extern void flash_draw(void);

extern void *D_222A98;

/* Advances lifetime counter on object arg0, destroys it if expired/dead, else toggles flag and schedules draw callback. */
void flash_update(FlashMoby *arg0)
{
    FlashData *ext;

    arg0->f6A++;
    ext = arg0->fAC;
    if (arg0 == 0 || arg0->f20 == 0xFE || arg0->f20 == 0xFD ||
        arg0->fB8 == 0 || arg0->fB8->f20 == 0xFE || arg0->fB8->f20 == 0xFD ||
        arg0->f6A >= ext->lifetime_frames) {
        func_L00_005DD4A0(arg0);
        return;
    }
    if (func_L00_005BCA18(&ext->blink_timer) != 0) {
        ext->visible_flag ^= 1;
        ext->blink_timer = func_L00_005E60D0(2, 4);
    }
    func_L00_005B0038(&D_222A98, flash_draw, (s32)arg0);
}
