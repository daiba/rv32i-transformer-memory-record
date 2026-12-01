ENTRY(_start)

MEMORY
{
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

PHDRS
{
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS
{
    . = ORIGIN(RAM);

    .text : {
        *(.text.init)
        *(.text .text.*)
    } > RAM :text

    .rodata : {
        *(.rodata .rodata.*)
    } > RAM :text

    .data : {
        *(.data .data.*)
    } > RAM :data

    .bss (NOLOAD) : {
        *(.bss .bss.*)
        *(COMMON)
    } > RAM :data

    .stack (NOLOAD) : {
        . = ALIGN(16);
        . += 1024;
        _stack_top = .;
    } > RAM :data
}
