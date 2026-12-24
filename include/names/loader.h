#ifndef NAMES_LOADER_H
#define NAMES_LOADER_H

/*
 * Readable names of the loader's functions and data (docs/build/packed-executable.md), after
 * rac3-decomp's include/names/i5bootn.h. A name stands for the address name, so the object files and
 * the tables keep that one; tools/layout.py reads this file. NTSC-U addresses: the functions are at
 * the same ones on PAL, the zero-initialised data is 0x1000 further there (tools/audit_loader_relocs.py).
 */
#define loader_reent D_00805368
#define loader_tlb_config D_008059B8
#define loader_packed_image D_00806080
#define loader_unpack_buffer D_0099D580

#define loader_entry func_00800008
#define loader_kernel_exit func_00800158
#define loader_unpack func_00800160
#define loader_unpack_read func_00800430
#define loader_unpack_wait func_00800450
#define loader_load_payload func_00800488
#define loader_main func_00800698
#define loader_libc_exit func_008006E0
#define loader_copy_bytes func_00800790
#define loader_exit_init_tlb func_008007C0
#define loader_exit_with_tlb_reset func_008007C8
#define loader_set_crt_mode func_00800820
#define loader_exit_system_call func_00800840
#define loader_load_exec_system_call func_00800860
#define loader_add_intc_handler func_00800900
#define loader_add_intc_handler_arg func_00800910
#define loader_remove_intc_handler func_00800920
#define loader_add_dmac_handler func_00800930
#define loader_add_dmac_handler_arg func_00800940
#define loader_remove_dmac_handler func_00800950
#define loader_enable_intc func_00800960
#define loader_disable_intc func_00800970
#define loader_enable_dmac func_00800980
#define loader_disable_dmac func_00800990
#define loader_set_alarm func_008009A0
#define loader_create_thread func_00800A20
#define loader_delete_thread func_00800A30
#define loader_start_thread func_00800A40
#define loader_exit_thread func_00800A60
#define loader_terminate_thread func_00800A70
#define loader_change_thread_priority func_00800AB0
#define loader_rotate_thread_ready_queue func_00800AD0
#define loader_get_thread_id func_00800B10
#define loader_refer_thread_status func_00800B20
#define loader_sleep_thread func_00800B40
#define loader_wakeup_thread func_00800B50
#define loader_interrupt_wakeup_thread func_00800B60
#define loader_suspend_thread func_00800B90
#define loader_resume_thread func_00800BB0
#define loader_end_of_heap func_00800C00
#define loader_create_sema func_00800C20
#define loader_delete_sema func_00800C30
#define loader_signal_sema func_00800C40
#define loader_interrupt_signal_sema func_00800C50
#define loader_wait_sema func_00800C60
#define loader_poll_sema func_00800C70
#define loader_refer_sema_status func_00800C90
#define loader_set_osd_config_param func_00800CC0
#define loader_get_osd_config_param func_00800CD0
#define loader_kernel_set_tlb_entry func_00800D80
#define loader_get_entry_address func_00800DD0
#define loader_flush_cache func_00800EA0
#define loader_sif_stop_dma func_00800EF0
#define loader_get_osd_config_param2 func_00800F30
#define loader_gs_get_imr func_00800F40
#define loader_gs_put_imr func_00800F60
#define loader_set_vsync_flag func_00800F90
#define loader_set_syscall func_00800FA0
#define loader_sif_dma_status func_00800FC0
#define loader_sif_set_dma func_00800FE0
#define loader_sif_set_dma_interrupt func_00800FF0
#define loader_sif_set_d_chain func_00801000
#define loader_sif_set_d_chain_interrupt func_00801010
#define loader_sif_set_reg func_00801020
#define loader_sif_get_reg func_00801030
#define loader_deci2_call func_00801050
#define loader_get_memory_size func_00801080
#define loader_init_tlb func_00801090
#define loader_copy_words func_008010A8
#define loader_set_tlb_entry func_008010E8
#define loader_init_tlb_for_memory func_008010F8
#define loader_init_tlb_entries func_00801138
#define loader_putc_raw func_008014A0
#define loader_putc func_008014D8
#define loader_kprintf_ftoi func_00801510
#define loader_kprintf_print_double func_008015A0
#define loader_kprintf_core func_00801778
#define loader_kprintf_serial_putc func_00802490
#define loader_kprintf_bounded func_008024B8
#define loader_kprintf func_00802508
#define loader_disable_interrupts func_00802588
#define loader_enable_interrupts func_008025D8

#endif
