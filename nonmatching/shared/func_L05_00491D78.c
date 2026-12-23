/* Not matching yet: BYTES 22/700 (tools/try_func.py func_L05_00491D78 --diff). Not part of the build. */
typedef int u128 __attribute__((mode(TI)));

typedef struct {
    s32 w[24];
} Block;

typedef struct {
    u8 pad0[0x10];
    u128 f10;
    u8 pad20[0x10];
    u64 f30;
    u8 pad38[0x60];
    s32 f98;
} Moby;

typedef struct Node {
    Moby *f0;
    Moby *f4;
    struct Node *f8;
    f32 fC;
    f32 f10;
    f32 f14;
} Node;

typedef struct {
    u8 pad0[0x264];
    Node *f264;
} Pvar;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0xAC - 0x21];
    Pvar *fAC;
} Owner;

extern Block D_00397850;
extern Block D_003A7AE8;
extern char D_0022289C[4];
extern void func_00492CA0(void);
extern void func_L00_005B0038(void *, void *, s32);
extern void func_L05_00492DB0(void *, void *, u128, u128);

static inline void fadeNode(Node *node, f32 step) {
    node->fC += step;
    if (node->fC > 1.0f) {
        node->fC = 1.0f;
    }
}

static inline void scrollNodeV(Node *node, f32 step) {
    node->f14 += step;
    while (node->f14 > 1.0f) {
        node->f14 -= 1.0f;
    }
}

// Resets the shared block, then advances every link node of a live moby and drops dead ones.
void func_L05_00491D78(Owner *arg0) {
    Pvar *p;
    Node *node;
    Node **link;

    D_00397850 = D_003A7AE8;
    D_00397850.w[0] = 4;
    if (arg0 == 0 || arg0->f20 == 0xFE || arg0->f20 == 0xFD) {
        return;
    }
    p = arg0->fAC;
    if (p == 0) {
        return;
    }
    link = &p->f264;
    node = p->f264;
    while (node != 0) {
        if (((node->f0->f30 & 0x104100000000ULL) == 0x4100000000ULL && node->f0->f98 == 0)
            || ((node->f4->f30 & 0x104100000000ULL) == 0x4100000000ULL && node->f4->f98 == 0)) {
            *link = node->f8;
            node->f0 = 0;
            node = *link;
        } else {
            fadeNode(node, 0.06666667f);
            scrollNodeV(node, 0.016666668f);
            node->f10 += 0.033333335f;
            while (node->f10 > 1.0f) {
                node->f10 -= 1.0f;
            }
            func_L05_00492DB0(arg0, node->f0, node->f0->f10, node->f4->f10);
            link = &node->f8;
            node = node->f8;
        }
    }
    func_L00_005B0038(D_0022289C, func_00492CA0, (s32)arg0);
}
