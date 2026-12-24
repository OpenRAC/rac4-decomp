#include "common.h"
#include "asm_func.h"

/*
 * The system calls of Sony's kernel library: the service number goes in $3 and syscall traps with no frame, which
 * SN GCC cannot emit from C. A negative number is the form for interrupt handlers.
 */

/* System call 0. */
ASM_FUNC(func_00800800,
    "    addiu $3, $0, 0x0\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 1. */
ASM_FUNC(func_00800810,
    "    addiu $3, $0, 0x1\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 2 (set_crt_mode). */
ASM_FUNC(func_00800820,
    "    addiu $3, $0, 0x2\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 3. */
ASM_FUNC(func_00800830,
    "    addiu $3, $0, 0x3\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 4 (exit). */
ASM_FUNC(func_00800840,
    "    addiu $3, $0, 0x4\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 5. */
ASM_FUNC(func_00800850,
    "    addiu $3, $0, 0x5\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 6 (load_exec). */
ASM_FUNC(func_00800860,
    "    addiu $3, $0, 0x6\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 7. */
ASM_FUNC(func_00800870,
    "    addiu $3, $0, 0x7\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 8. */
ASM_FUNC(func_00800880,
    "    addiu $3, $0, 0x8\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 9. */
ASM_FUNC(func_00800890,
    "    addiu $3, $0, 0x9\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 10. */
ASM_FUNC(func_008008A0,
    "    addiu $3, $0, 0xA\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 11. */
ASM_FUNC(func_008008B0,
    "    addiu $3, $0, 0xB\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 12. */
ASM_FUNC(func_008008C0,
    "    addiu $3, $0, 0xC\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 13. */
ASM_FUNC(func_008008D0,
    "    addiu $3, $0, 0xD\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 14. */
ASM_FUNC(func_008008E0,
    "    addiu $3, $0, 0xE\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 15. */
ASM_FUNC(func_008008F0,
    "    addiu $3, $0, 0xF\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 16 (add_intc_handler). */
ASM_FUNC(func_00800900,
    "    addiu $3, $0, 0x10\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 16 (add_intc_handler_arg). */
ASM_FUNC(func_00800910,
    "    addiu $3, $0, 0x10\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 17 (remove_intc_handler). */
ASM_FUNC(func_00800920,
    "    addiu $3, $0, 0x11\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 18 (add_dmac_handler). */
ASM_FUNC(func_00800930,
    "    addiu $3, $0, 0x12\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 18 (add_dmac_handler_arg). */
ASM_FUNC(func_00800940,
    "    addiu $3, $0, 0x12\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 19 (remove_dmac_handler). */
ASM_FUNC(func_00800950,
    "    addiu $3, $0, 0x13\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 20 (enable_intc). */
ASM_FUNC(func_00800960,
    "    addiu $3, $0, 0x14\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 21 (disable_intc). */
ASM_FUNC(func_00800970,
    "    addiu $3, $0, 0x15\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 22 (enable_dmac). */
ASM_FUNC(func_00800980,
    "    addiu $3, $0, 0x16\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 23 (disable_dmac). */
ASM_FUNC(func_00800990,
    "    addiu $3, $0, 0x17\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 252 (set_alarm). */
ASM_FUNC(func_008009A0,
    "    addiu $3, $0, 0xFC\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 253. */
ASM_FUNC(func_008009B0,
    "    addiu $3, $0, 0xFD\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -26. */
ASM_FUNC(func_008009C0,
    "    addiu $3, $0, -0x1A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -27. */
ASM_FUNC(func_008009D0,
    "    addiu $3, $0, -0x1B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -28. */
ASM_FUNC(func_008009E0,
    "    addiu $3, $0, -0x1C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -29. */
ASM_FUNC(func_008009F0,
    "    addiu $3, $0, -0x1D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -254. */
ASM_FUNC(func_00800A00,
    "    addiu $3, $0, -0xFE\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -255. */
ASM_FUNC(func_00800A10,
    "    addiu $3, $0, -0xFF\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 32 (create_thread). */
ASM_FUNC(func_00800A20,
    "    addiu $3, $0, 0x20\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 33 (delete_thread). */
ASM_FUNC(func_00800A30,
    "    addiu $3, $0, 0x21\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 34 (start_thread). */
ASM_FUNC(func_00800A40,
    "    addiu $3, $0, 0x22\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 35. */
ASM_FUNC(func_00800A50,
    "    addiu $3, $0, 0x23\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 36 (exit_thread). */
ASM_FUNC(func_00800A60,
    "    addiu $3, $0, 0x24\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 37 (terminate_thread). */
ASM_FUNC(func_00800A70,
    "    addiu $3, $0, 0x25\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -38. */
ASM_FUNC(func_00800A80,
    "    addiu $3, $0, -0x26\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 39. */
ASM_FUNC(func_00800A90,
    "    addiu $3, $0, 0x27\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 40. */
ASM_FUNC(func_00800AA0,
    "    addiu $3, $0, 0x28\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 41 (change_thread_priority). */
ASM_FUNC(func_00800AB0,
    "    addiu $3, $0, 0x29\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -42. */
ASM_FUNC(func_00800AC0,
    "    addiu $3, $0, -0x2A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 43 (rotate_thread_ready_queue). */
ASM_FUNC(func_00800AD0,
    "    addiu $3, $0, 0x2B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -44. */
ASM_FUNC(func_00800AE0,
    "    addiu $3, $0, -0x2C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 45. */
ASM_FUNC(func_00800AF0,
    "    addiu $3, $0, 0x2D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -46. */
ASM_FUNC(func_00800B00,
    "    addiu $3, $0, -0x2E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 47 (get_thread_id). */
ASM_FUNC(func_00800B10,
    "    addiu $3, $0, 0x2F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 48 (refer_thread_status). */
ASM_FUNC(func_00800B20,
    "    addiu $3, $0, 0x30\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -49. */
ASM_FUNC(func_00800B30,
    "    addiu $3, $0, -0x31\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 50 (sleep_thread). */
ASM_FUNC(func_00800B40,
    "    addiu $3, $0, 0x32\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 51 (wakeup_thread). */
ASM_FUNC(func_00800B50,
    "    addiu $3, $0, 0x33\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -52 (interrupt_wakeup_thread). */
ASM_FUNC(func_00800B60,
    "    addiu $3, $0, -0x34\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 53. */
ASM_FUNC(func_00800B70,
    "    addiu $3, $0, 0x35\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -54. */
ASM_FUNC(func_00800B80,
    "    addiu $3, $0, -0x36\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 55 (suspend_thread). */
ASM_FUNC(func_00800B90,
    "    addiu $3, $0, 0x37\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -56. */
ASM_FUNC(func_00800BA0,
    "    addiu $3, $0, -0x38\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 57 (resume_thread). */
ASM_FUNC(func_00800BB0,
    "    addiu $3, $0, 0x39\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -58. */
ASM_FUNC(func_00800BC0,
    "    addiu $3, $0, -0x3A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 59. */
ASM_FUNC(func_00800BD0,
    "    addiu $3, $0, 0x3B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 60. */
ASM_FUNC(func_00800BE0,
    "    addiu $3, $0, 0x3C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 61. */
ASM_FUNC(func_00800BF0,
    "    addiu $3, $0, 0x3D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 62 (end_of_heap). */
ASM_FUNC(func_00800C00,
    "    addiu $3, $0, 0x3E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 63. */
ASM_FUNC(func_00800C10,
    "    addiu $3, $0, 0x3F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 64 (create_sema). */
ASM_FUNC(func_00800C20,
    "    addiu $3, $0, 0x40\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 65 (delete_sema). */
ASM_FUNC(func_00800C30,
    "    addiu $3, $0, 0x41\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 66 (signal_sema). */
ASM_FUNC(func_00800C40,
    "    addiu $3, $0, 0x42\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -67 (interrupt_signal_sema). */
ASM_FUNC(func_00800C50,
    "    addiu $3, $0, -0x43\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 68 (wait_sema). */
ASM_FUNC(func_00800C60,
    "    addiu $3, $0, 0x44\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 69 (poll_sema). */
ASM_FUNC(func_00800C70,
    "    addiu $3, $0, 0x45\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -70. */
ASM_FUNC(func_00800C80,
    "    addiu $3, $0, -0x46\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 71 (refer_sema_status). */
ASM_FUNC(func_00800C90,
    "    addiu $3, $0, 0x47\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -72. */
ASM_FUNC(func_00800CA0,
    "    addiu $3, $0, -0x48\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 73. */
ASM_FUNC(func_00800CB0,
    "    addiu $3, $0, 0x49\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 74 (set_osd_config_param). */
ASM_FUNC(func_00800CC0,
    "    addiu $3, $0, 0x4A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 75 (get_osd_config_param). */
ASM_FUNC(func_00800CD0,
    "    addiu $3, $0, 0x4B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 76. */
ASM_FUNC(func_00800CE0,
    "    addiu $3, $0, 0x4C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 77. */
ASM_FUNC(func_00800CF0,
    "    addiu $3, $0, 0x4D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 78. */
ASM_FUNC(func_00800D00,
    "    addiu $3, $0, 0x4E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 79. */
ASM_FUNC(func_00800D10,
    "    addiu $3, $0, 0x4F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 80. */
ASM_FUNC(func_00800D20,
    "    addiu $3, $0, 0x50\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 81. */
ASM_FUNC(func_00800D30,
    "    addiu $3, $0, 0x51\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 82. */
ASM_FUNC(func_00800D40,
    "    addiu $3, $0, 0x52\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -83. */
ASM_FUNC(func_00800D50,
    "    addiu $3, $0, -0x53\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 84. */
ASM_FUNC(func_00800D60,
    "    addiu $3, $0, 0x54\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -85. */
ASM_FUNC(func_00800D70,
    "    addiu $3, $0, -0x55\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 86 (set_tlb_entry). */
ASM_FUNC(func_00800D80,
    "    addiu $3, $0, 0x56\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 87. */
ASM_FUNC(func_00800D90,
    "    addiu $3, $0, 0x57\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -88. */
ASM_FUNC(func_00800DA0,
    "    addiu $3, $0, -0x58\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 89. */
ASM_FUNC(func_00800DB0,
    "    addiu $3, $0, 0x59\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -90. */
ASM_FUNC(func_00800DC0,
    "    addiu $3, $0, -0x5A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 91 (get_entry_address). */
ASM_FUNC(func_00800DD0,
    "    addiu $3, $0, 0x5B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 92. */
ASM_FUNC(func_00800DE0,
    "    addiu $3, $0, 0x5C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -92. */
ASM_FUNC(func_00800DF0,
    "    addiu $3, $0, -0x5C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 93. */
ASM_FUNC(func_00800E00,
    "    addiu $3, $0, 0x5D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -93. */
ASM_FUNC(func_00800E10,
    "    addiu $3, $0, -0x5D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 94. */
ASM_FUNC(func_00800E20,
    "    addiu $3, $0, 0x5E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -94. */
ASM_FUNC(func_00800E30,
    "    addiu $3, $0, -0x5E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 95. */
ASM_FUNC(func_00800E40,
    "    addiu $3, $0, 0x5F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -95. */
ASM_FUNC(func_00800E50,
    "    addiu $3, $0, -0x5F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 96. */
ASM_FUNC(func_00800E60,
    "    addiu $3, $0, 0x60\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 97. */
ASM_FUNC(func_00800E70,
    "    addiu $3, $0, 0x61\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 98. */
ASM_FUNC(func_00800E80,
    "    addiu $3, $0, 0x62\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 99. */
ASM_FUNC(func_00800E90,
    "    addiu $3, $0, 0x63\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 100 (flush_cache). */
ASM_FUNC(func_00800EA0,
    "    addiu $3, $0, 0x64\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 102. */
ASM_FUNC(func_00800EB0,
    "    addiu $3, $0, 0x66\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -103. */
ASM_FUNC(func_00800EC0,
    "    addiu $3, $0, -0x67\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -104. */
ASM_FUNC(func_00800ED0,
    "    addiu $3, $0, -0x68\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -106. */
ASM_FUNC(func_00800EE0,
    "    addiu $3, $0, -0x6A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 107 (sif_stop_dma). */
ASM_FUNC(func_00800EF0,
    "    addiu $3, $0, 0x6B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 108. */
ASM_FUNC(func_00800F00,
    "    addiu $3, $0, 0x6C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 109. */
ASM_FUNC(func_00800F10,
    "    addiu $3, $0, 0x6D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 110. */
ASM_FUNC(func_00800F20,
    "    addiu $3, $0, 0x6E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 111 (get_osd_config_param2). */
ASM_FUNC(func_00800F30,
    "    addiu $3, $0, 0x6F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 112 (gs_get_imr). */
ASM_FUNC(func_00800F40,
    "    addiu $3, $0, 0x70\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -112. */
ASM_FUNC(func_00800F50,
    "    addiu $3, $0, -0x70\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 113 (gs_put_imr). */
ASM_FUNC(func_00800F60,
    "    addiu $3, $0, 0x71\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -113. */
ASM_FUNC(func_00800F70,
    "    addiu $3, $0, -0x71\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 114. */
ASM_FUNC(func_00800F80,
    "    addiu $3, $0, 0x72\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 115 (set_vsync_flag). */
ASM_FUNC(func_00800F90,
    "    addiu $3, $0, 0x73\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 116 (set_syscall). */
ASM_FUNC(func_00800FA0,
    "    addiu $3, $0, 0x74\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 117. */
ASM_FUNC(func_00800FB0,
    "    addiu $3, $0, 0x75\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 118 (sif_dma_status). */
ASM_FUNC(func_00800FC0,
    "    addiu $3, $0, 0x76\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -118. */
ASM_FUNC(func_00800FD0,
    "    addiu $3, $0, -0x76\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 119 (sif_set_dma). */
ASM_FUNC(func_00800FE0,
    "    addiu $3, $0, 0x77\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -119 (sif_set_dma_interrupt). */
ASM_FUNC(func_00800FF0,
    "    addiu $3, $0, -0x77\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 120 (sif_set_d_chain). */
ASM_FUNC(func_00801000,
    "    addiu $3, $0, 0x78\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call -120 (sif_set_d_chain_interrupt). */
ASM_FUNC(func_00801010,
    "    addiu $3, $0, -0x78\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 121 (sif_set_reg). */
ASM_FUNC(func_00801020,
    "    addiu $3, $0, 0x79\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 122 (sif_get_reg). */
ASM_FUNC(func_00801030,
    "    addiu $3, $0, 0x7A\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 123. */
ASM_FUNC(func_00801040,
    "    addiu $3, $0, 0x7B\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 124 (deci2_call). */
ASM_FUNC(func_00801050,
    "    addiu $3, $0, 0x7C\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 125. */
ASM_FUNC(func_00801060,
    "    addiu $3, $0, 0x7D\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 126. */
ASM_FUNC(func_00801070,
    "    addiu $3, $0, 0x7E\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 127 (get_memory_size). */
ASM_FUNC(func_00801080,
    "    addiu $3, $0, 0x7F\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);

/* System call 130 (init_tlb). */
ASM_FUNC(func_00801090,
    "    addiu $3, $0, 0x82\n"
    "    syscall\n"
    "    jr $31\n"
    "    nop\n"
);
