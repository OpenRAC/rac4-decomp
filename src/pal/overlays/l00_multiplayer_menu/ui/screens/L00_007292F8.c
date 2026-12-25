/* cflags: -O2 -G8 -Wuninitialized */
#include "common.h"
#include "names/pal/core.h"
extern void *D_002234A4;
extern char D_00220F68[], D_00220F70[], D_L00_00220F78[];
extern int func_00453CE8(void *);
extern int func_L00_0076CA60(void *, int);
extern void *libc_strncpy(void *, const void *, unsigned int);
extern int libc_sprintf(char *, const char *, ...);
extern int func_L00_00777640(void *, int, int, int *);
extern int func_L00_007292C0(void *, int);
#define FIELD(p, t, n) (*(t *)((char *)(p) + (n)))
typedef void (*SetTextMethod)(void *, const char *);
typedef void (*ClearMethod)(void *);
#define SETTEXT(p, s) FIELD(FIELD(p, void *, 0x58), SetTextMethod, 0xE8)(p, s)
#define CLEAR(p) FIELD(FIELD(p, void *, 0x58), ClearMethod, 0xE4)(p)
/* Counts down a refresh timer and, when it runs out, reloads the clan and fills the header
   widgets with its name, tag, win and loss style stat pairs and two stat counts. The timer
   restarts at 750 frames. */
void func_L00_007292F8(void *screen) {
    char tag[16];
    char name[16];
    char text[16];
    /* The selected PAL query copies 0x180 + 0x10 bytes into its fourth argument. */
    int stats[100];
    void *clan;
    void *widget;
    void *widget6;
    void *widget5;
    void *widget4;
    void *widget3;
    void *widget2;
    void *widget1;
    int first, second;
    clan = FIELD(D_002234A4, void *, 0x3C);
    func_00453CE8((char *)screen + 880);
    if (FIELD(screen, int, 880) <= 0) {
        func_L00_0076CA60(clan, 0);
        widget = FIELD(screen, void *, 0xC0);
        FIELD(screen, int, 880) = 750;
        SETTEXT(widget, (char *)clan + 4);
        libc_strncpy(tag, (char *)clan + 44, 4);
        tag[4] = 0;
        libc_sprintf(name, D_00220F68, tag);
        widget1 = FIELD(screen, void *, 0xD4);
        SETTEXT(widget1, name);
        if (func_L00_00777640(FIELD(D_002234A4, void *, 0x50), FIELD(clan, int, 0), 1, stats)) {
            libc_sprintf(text, D_00220F70, stats[2], stats[3]);
            widget2 = FIELD(screen, void *, 0xCC);
            SETTEXT(widget2, text);
            libc_sprintf(text, D_00220F70, stats[0], stats[1]);
            widget3 = FIELD(screen, void *, 0xD0);
            SETTEXT(widget3, text);
        } else {
            widget4 = FIELD(screen, void *, 0xCC);
            CLEAR(widget4);
            widget5 = FIELD(screen, void *, 0xD0);
            CLEAR(widget5);
        }
        first = func_L00_007292C0(clan, 4);
        second = func_L00_007292C0(clan, 10);
        libc_sprintf(text, D_L00_00220F78, first, second);
        widget6 = FIELD(screen, void *, 0xC8);
        SETTEXT(widget6, text);
    }
}
