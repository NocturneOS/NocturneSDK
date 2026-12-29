OUTPUT_FORMAT(elf32-i386)
ENTRY(_start)

SECTIONS {
    . = 0x20000000;

    .text : {
        *(.text*)
        *(.text.*)

	. = ALIGN(0x1000);
    }

    .preinit_array : {
        PROVIDE_HIDDEN(__preinit_array_start = .);
        KEEP(*(.preinit_array))
        PROVIDE_HIDDEN(__preinit_array_end = .);
    }

    .init_array : {
        PROVIDE_HIDDEN(__init_array_start = .);
        KEEP(*(SORT_BY_INIT_PRIORITY(.init_array.*)))
        KEEP(*(.init_array))
        PROVIDE_HIDDEN(__init_array_end = .);
    }

    .fini_array : {
        PROVIDE_HIDDEN(__fini_array_start = .);
        KEEP(*(SORT_BY_INIT_PRIORITY(.fini_array.*)))
        KEEP(*(.fini_array))
        PROVIDE_HIDDEN(__fini_array_end = .);
    }

    .ctors : {
        PROVIDE_HIDDEN(__libc_ctors_start = .);
        KEEP(*(.ctors))
        KEEP(*(.ctors.*))
        PROVIDE_HIDDEN(__libc_ctors_end = .);
    }

    .dtors : {
        PROVIDE_HIDDEN(__libc_dtors_start = .);
        KEEP(*(.dtors))
        KEEP(*(.dtors.*))
        PROVIDE_HIDDEN(__libc_dtors_end = .);
    }

    .data : {
        *(.data*)
        *(.data.*)

	. = ALIGN(0x1000);
    }

    .rodata : {
        *(.rodata*)
        *(.rodata.*)

	. = ALIGN(0x1000);
    }

    .bss : AT(ADDR(.bss)) {
        *(COMMON)
        *(.bss*)
        *(.bootstrap_stack)
        . = ALIGN(0x1000);
    }

    .eh_frame : {
        KEEP(*(.eh_frame))
    }

    /DISCARD/ : {
        *(.eh_frame_hdr)
    }
}
