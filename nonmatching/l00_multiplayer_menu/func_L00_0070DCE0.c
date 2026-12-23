/* Not matching yet: BYTES 7/744 (tools/try_func.py func_L00_0070DCE0 --diff). Not part of the build. */
typedef struct {
    s32 f0;
    u8 f4;
    s32 f8;
    s32 fC;
    u8 f10;
    u8 pad11[0xF];
    s32 f20;
    s32 f24;
    s32 f28;
} Type1;

typedef struct {
    char c[3];
} Tag;

typedef struct Request {
    s32 word_00, word_04, word_08;
    char text_0c[15];
    char text_1b[384];
    struct Request *next_19c;
} Request;

extern s32 func_0011D920(s8 *arg0, s8 *arg1, ...);
extern u64 func_0012E370(void);
extern u64 func_0012FEB0(u64, u64);
extern s32 func_L00_00709AC8(Request *request);

extern char D_00220B30[];
extern char D_00220B60[];
extern Tag D_00220B68[];
extern Tag D_00220B70[];
extern Tag D_00220B78[];
extern Type1 D_003B1738[];
extern s32 D_003F41D0[];
s32 D_00220B0C = 0;
s32 D_00220B18 = 0;

/* Sends the slot list request for the entry matching id and records the time and retry count. */
s32 func_L00_0070DCE0(s32 id)
{
    Request request;
    s32 i;
    s32 k;
    s32 none;
    s32 result = 0;
    char *text;

    for (k = 0; k < 5; k++) {
        if (id == D_003B1738[k].f0) {
            break;
        }
    }
    none = -1;
    i = k == 5 ? none : k;
    if (i != none) {
        char *s;
        s32 j;

        request.word_00 = D_003F41D0[13];
        request.word_04 = 1;
        request.word_08 = id;
        text = request.text_1b;
        if (D_00220B18 == 1) {
            *(Tag *)text = D_00220B68[0];
            s = text + 2;
        } else if (D_00220B18 == 2) {
            *(Tag *)text = D_00220B70[0];
            s = text + 2;
        } else {
            *(Tag *)text = D_00220B78[0];
            s = text + 2;
        }
        func_0011D920((s8 *)s, (s8 *)D_00220B60, D_00220B0C);
        s += 9;
        for (j = 0; j < 5; j++) {
            if (D_003B1738[j].f4) {
                *s = '+';
            } else {
                *s = '-';
            }
            s++;
            if (D_003B1738[j].f8 == 1) {
                *s = '1';
            } else {
                *s = '2';
            }
            s++;
            func_0011D920((s8 *)s, (s8 *)D_00220B30, D_003B1738[j].f0);
            s += 8;
        }
        result = func_L00_00709AC8(&request);
        if (result != 0) {
            s32 time = (s32)func_0012FEB0(func_0012E370(), 0x24000);
            D_003B1738[i].f20 = 1;
            D_003B1738[i].f24 = time;
        } else {
            s32 time = (s32)func_0012FEB0(func_0012E370(), 0x24000);
            D_003B1738[i].f20 = 0;
            D_003B1738[i].f24 = time;
            D_003B1738[i].f28--;
        }
        request.word_00 = D_003F41D0[14];
        s = text;
        for (j = 0; j < 5; j++) {
            func_0011D920((s8 *)s, (s8 *)D_00220B60, D_003B1738[j].fC);
            s += 9;
        }
        func_L00_00709AC8(&request);
    }
    return result;
}
