SECTIONS {
    .music : {
        __music_start = .;
        KEEP(*(.music))
        __music_end = .;
    }

    .maps : {
        __maps_start = .;
        KEEP(*(.maps))
        __maps_end = .;
    }
}
INSERT AFTER .bss;