#include "common.h"
#include "ee_color.h"
typedef struct {
    int image;
    char text[64];
    /* The sixth dot can be followed by a write at index 7. */
    char dots[8];
} Screen;
extern Screen D_00328990;
extern int D_001DFD74[], D_002212CC;
extern s32 D_001D3FC0[];
extern char D_00220A40[], D_00220A48[];
extern int func_004E7E58(int, int, int, int);
extern void func_004492A8(int);
extern u32 func_0011AB04(const char *);
extern void *func_0011A518(void *, int, int);
extern s32 func_0011D920(char *, const char *, ...);
extern void func_004576A0(void *, int, int, int, int, int, int, int, int);
extern void func_00456690(void *, u64, char *, u32, u64, f32, f32);
extern void func_004493D8(void);
extern void func_0044A540(int, int, int, int, s64);
void func_004F6780(void) {
    u8 style[32];
    func_004E7E58(D_00328990.image, D_001DFD74[0], 512, 512);
    func_004492A8(1);
    __builtin_memcpy(D_00328990.text, D_00220A40, 8);
    if (!(D_002212CC & 3)) {
        char *dots = D_00328990.dots;
        if (func_0011AB04(dots) < 6) {
            dots[func_0011AB04(dots)] = '.';
            dots[func_0011AB04(dots) + 1] = 0;
        } else
            func_0011A518(dots, 0, 7);
    }
    func_0011D920(D_00328990.text, D_00220A48, D_00328990.text, D_00328990.dots);
    func_004576A0(style, 0, D_001D3FC0[1], 0, D_001D3FC0[0], 333, 227, 16, 2);
    func_00456690(style, ee_rgb(128, 128, 128) | ee_alpha(128), D_00328990.text,
                  func_0011AB04(D_00328990.text), ee_alpha(128), 1.0f, 1.0f);
    func_004493D8();
    func_0044A540(270, 300, 350, 470, (s32)ee_alpha(128));
}
