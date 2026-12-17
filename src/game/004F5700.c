#include "common.h"
#include "ee_color.h"
typedef struct {
    int image;
    char text[64];
    /* The sixth dot can be followed by a write at index 7. */
    char dots[8];
} Screen;
extern Screen D_00328990;
extern int D_001DFCF4[], D_002211CC;
extern s32 D_001D3F40[];
extern char D_002209A0[], D_002209A8[];
extern int func_004E7E58(int, int, int, int);
extern void func_00448C68(int);
extern u32 func_0011AB04(const char *);
extern void *func_0011A518(void *, int, int);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_004576A0(void *, int, int, int, int, int, int, int, int);
extern void func_00455E78(void *, u64, char *, u32, u64, f32, f32);
extern void func_00448D98(void);
extern void func_00449E98(int, int, int, int, s64);
void func_004F5700(void) {
    u8 style[32];
    func_004E7E58(D_00328990.image, D_001DFCF4[0], 512, 512);
    func_00448C68(1);
    __builtin_memcpy(D_00328990.text, D_002209A0, 8);
    if (!(D_002211CC & 3)) {
        char *dots = D_00328990.dots;
        if (func_0011AB04(dots) < 6) {
            dots[func_0011AB04(dots)] = '.';
            dots[func_0011AB04(dots) + 1] = 0;
        } else
            func_0011A518(dots, 0, 7);
    }
    func_0011D920(D_00328990.text, D_002209A8, D_00328990.text, D_00328990.dots);
    func_004576A0(style, 0, D_001D3F40[1], 0, D_001D3F40[0], 333, 227, 16, 2);
    func_00455E78(style, ee_rgb(128, 128, 128) | ee_alpha(128), D_00328990.text,
                  func_0011AB04(D_00328990.text), ee_alpha(128), 1.0f, 1.0f);
    func_00448D98();
    func_00449E98(270, 300, 350, 470, (s32)ee_alpha(128));
}
