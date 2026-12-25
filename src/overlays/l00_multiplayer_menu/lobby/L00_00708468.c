/* cflags: -fno-strength-reduce */
#include "common.h"
#include "names/core.h"

typedef struct {
    u8 b[8];
} Id;

typedef struct {
    char text[0x100];
    Id id;
    void (*done)(void);
} Request;

u8 D_002209E9 = 0;
s32 D_002209EC = 0xffffffff;
extern s32 D_002233A8;
extern s32 func_01EA8DC8(Id *list, s32 max, s32 *count);
extern char *libc_strcpy(char *, char *);
extern void libc_strncpy(void *, void *, s32);
extern u64 timer_get_ticks(void);
extern s64 func_0012FEB0(s64, s64);
extern s32 func_01EA7F50(Request *request);
extern void func_0015A050(void);
extern void func_L00_00708600(void);

/* Sends the text to each of up to two peers in turn, waiting for each reply; returns 1 and the
   name of the first one that accepts. */
s32 func_L00_00708468(u8 *name, char *text) {
    Id list[2];
    Request request;
    s32 count;
    s32 found = 0;
    s32 start;
    s32 done;
    s32 elapsed;
    s32 i;
    s32 next;

    if (func_01EA8DC8(list, 2, &count) == 0) {
        for (i = 0; found == 0 && i < count; i = next) {
            next = i + 1;
            D_002209E9 = 1;
            libc_strcpy(request.text, text);
            request.id = *(list + i);
            request.done = func_L00_00708600;
            start = func_0012FEB0(timer_get_ticks(), 0x24000);
            if (func_01EA7F50(&request) == 0) {
                done = 0;
                do {
                    func_0015A050();
                    elapsed = (s32)func_0012FEB0(timer_get_ticks(), 0x24000) - start;
                    if (D_002209E9 == 0 || elapsed > 0x9C40) {
                        done = 1;
                    }
                } while (done == 0);
                if (D_002209E9 == 0 && D_002209EC == 0) {
                    libc_strncpy(name, ((u8 *)&D_002233A8), 0x10);
                    found = 1;
                    name[0xF] = 0;
                }
            }
        }
        D_002209E9 = 0;
    }
    return found;
}
