#ifndef ASM_FUNC_H
#define ASM_FUNC_H

/*
 * ASM_FUNC(name, body): a function that was hand-written assembly in the
 * original, so its assembly is the source, as rac3-decomp's ASM_FUNC. Use it
 * only where retail shows the function was not compiled: instructions SN GCC
 * never emits (for example `cvt.s.w` straight on an argument register or the
 * R5900 accumulator pair `adda.s`/`madd.s`), no compiler prologue, and a
 * hand-written twin in rac3-decomp's asm/handwritten. BODY is the
 * instructions, one string per line, as retail has them, with numbered
 * GPRs ($2, $31): SN's assembler does not take the register names.
 * tools/layout.py counts an ASM_FUNC as a definition.
 */
#define ASM_FUNC(NAME, BODY)                                   \
    __asm__(".section .text\n"                                 \
            "    .align 3\n"                                   \
            "    .set noat\n"                                  \
            "    .set noreorder\n"                             \
            "    .globl " #NAME "\n"                           \
            "    .type " #NAME ", @function\n"                 \
            "    .ent " #NAME "\n"                             \
            #NAME ":\n"                                        \
            BODY                                               \
            "    .end " #NAME "\n"                             \
            "    .size " #NAME ", . - " #NAME "\n"             \
            "    .set reorder\n"                               \
            "    .set at\n")

#endif
