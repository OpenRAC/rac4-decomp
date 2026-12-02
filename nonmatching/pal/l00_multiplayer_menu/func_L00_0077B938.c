/* PAL SCES_532.85 near miss.
 * SIZE 248/252. The compiler emits one instruction for -1 instead of lui and ori. The context and index saved registers differ.
 * Reproduce: python3 tools/check_func.py --version pal func_L00_0077B938 nonmatching/pal/l00_multiplayer_menu/func_L00_0077B938.c --diff
 */
typedef struct {
    s32 f0;
} Item;

typedef struct {
    u8 pad0[8];
    u32 f8;
} List;

typedef struct {
    u8 pad0[4];
    s32 f4;
    List *f8;
    s32 fC;
} Type1;

extern Item *func_L00_0077AA88(List *, u32);
extern void func_L00_0077A518(Item *);

/* Clear bit 2 on the short list, or set bit 1, then store the done state. */
void func_L00_0077B938(s32 a0, s32 a1, s32 flag, Type1 *ctx) {
    if (flag == 0) {
        u32 i;
        Item *row;

        if (ctx->f8->f8 != 0) {
            i = 0;
            do {
                row = func_L00_0077AA88(ctx->f8, i);
                if (row->f0 & 4) {
                    func_L00_0077A518(row);
                }
                i += 1;
            } while (i < ctx->f8->f8);
        }
    } else {
        u32 j;
        Item *row;

        if (ctx->f8->f8 != 0) {
            j = 0;
            do {
                row = func_L00_0077AA88(ctx->f8, j);
                if (row->f0 & 4) {
                    func_L00_0077A518(row);
                    row->f0 |= 2;
                }
                j += 1;
            } while (j < ctx->f8->f8);
        }
    }
    ctx->f4 = 6;
    ctx->fC = -1;
}
