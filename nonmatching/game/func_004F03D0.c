/* Not matching yet: SIZE ours 500 / disc 492 (tools/try_func.py func_004F03D0 --diff). Not part of the build. */
/* cflags: -mno-split-addresses */
extern u32 D_00221EE0[2];
extern void func_003A1028(u32, s32);
extern s32 D_0021DE6C;
extern volatile s32 D_00221EEC;
extern volatile s32 D_00221EF0;
extern volatile s32 D_00221EF4;
extern volatile s32 D_00221EF8;
extern volatile s32 D_00221EFC;
extern volatile s32 D_00221F00;
extern s32 D_00221EA8;
extern u32 *func_00139AB8(s32);
extern void func_00139DA0(u32 *, s32 *);
extern s32 func_00131A08(int, int);
typedef struct { volatile s32 state; u8 pad4[0x3C]; u8 buf0[0x13F00]; u8 buf1[0x13F00]; } MovieFrameTagEntryMp;
extern MovieFrameTagEntryMp *func_003B2D40(s32);

s32 func_004F03D0(void)
{
    u32 *gif_channel = func_00139AB8(2);
    MovieFrameTagEntryMp *entry;
    s32 v;

    D_00221EFC = D_0021DE6C ? D_00221EFC ^ 1 : (*(volatile unsigned long *)0x12001000 >> 13) & 1;
    if (D_00221EF0 != 0) {
        D_00221EF4++;
        D_00221F00 = func_00131A08(1, 0);
        if (D_00221F00 == 0) {
            entry = func_003B2D40(D_00221EA8);
            if (entry == 0) {
                __asm__ __volatile__("sync");
                __asm__ __volatile__("ei");
                return 0;
            }
            if (D_00221EFC == 0 && entry->state == 2) {
                func_00131A08(0, 0);
                func_003A1028((D_00221EE0[0] & 0x0FFFFFFF) | 0x20000000, 0);
                func_00139DA0(gif_channel, (s32 *)entry->buf0);
                entry->state = 1;
                D_00221EEC++;
            } else if (D_00221EFC == 1 && entry->state == 1) {
                func_00131A08(0, 0);
                func_003A1028((D_00221EE0[1] & 0x0FFFFFFF) | 0x20000000, 0);
                func_00139DA0(gif_channel, (s32 *)entry->buf1);
                entry->state = 0;
                D_00221EEC++;
                D_00221EF8 = 1;
            }
        }
    }
    __asm__ __volatile__("sync");
    __asm__ __volatile__("ei");
    return 0;
}
