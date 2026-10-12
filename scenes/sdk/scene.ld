/* SF3Sync scene code: linked at the address build_scenes.py chooses after the base scene's file and
 * the memory it uses past its end (ORIGIN is substituted by the build). One flat blob: code,
 * read-only data, data; no .bss (zero-initialised variables are placed in .data). */
ENTRY(_scene_entry_dummy)
SECTIONS
{
    . = @ORIGIN@;
    .text : {
        *(.text.tables) *(.text .text.*)
        *(.rodata .rodata.*)
        *(.data .data.*)
        *(.bss .bss.* COMMON)
        . = ALIGN(4);
    }
    /DISCARD/ : { *(.comment) *(.note*) *(.eh_frame*) }
}
_scene_entry_dummy = .;
