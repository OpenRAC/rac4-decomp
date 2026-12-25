/* cflags: -fno-schedule-insns -fno-schedule-insns2 */
#include "common.h"
#include "names/level_00.h"
extern s32 mp_preview_skin;
void func_L00_00717C68();                        /* extern */
s32 func_L00_0071B478();                        /* extern */
s32 func_L00_0071BB58(void *);                  /* extern */
s32 func_L00_0071BC68(void *);                  /* extern */

/* Screen enter step: runs the shared menu steps, forgets the last chosen value (-1), clears the
   two output pointers and the controller word, and calls func_L00_00717C68. */
void func_L00_00763C00(void *menu) {
    func_L00_0071B478();
    func_L00_0071BC68(menu);
    func_L00_0071BB58(menu);
    mp_preview_skin = -1;
    (*(s32 *)((u8 *)(menu) + 0x264)) = 0;
    (*(s32 *)((u8 *)(menu) + 0x268)) = 0;
    (*(s32 *)((u8 *)(menu) + 0x260)) = 0;
    func_L00_00717C68();
}
