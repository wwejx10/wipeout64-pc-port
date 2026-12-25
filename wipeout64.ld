SECTIONS
{
    HIDDEN(__romPos = 0);
    __romPos = 0x0;
    header_ROM_START = __romPos;
    header_VRAM = ADDR(.header);
    .header : AT(header_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        header_DATA_START = .;
        build/asm/header.s.o(.data);
        header_DATA_END = .;
        header_DATA_SIZE = ABSOLUTE(header_DATA_END - header_DATA_START);
    }
    __romPos += SIZEOF(.header);
    header_ROM_END = __romPos;
    header_VRAM_END = .;

    __romPos = 0x40;

    ipl3_ROM_START = __romPos;
    ipl3_VRAM = ADDR(.ipl3);
    .ipl3 : AT(ipl3_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ipl3_DATA_START = .;
        build/assets/ipl3.bin.o(.data);
        ipl3_DATA_END = .;
        ipl3_DATA_SIZE = ABSOLUTE(ipl3_DATA_END - ipl3_DATA_START);
    }
    __romPos += SIZEOF(.ipl3);
    ipl3_ROM_END = __romPos;
    ipl3_VRAM_END = .;

    __romPos = 0x1000;

    boot_ROM_START = __romPos;
    boot_VRAM = ADDR(.boot);
    .boot 0x80000400 : AT(boot_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        boot_TEXT_START = .;
        build/asm/boot.s.o(.text);
        . = ALIGN(., 1);
        boot_TEXT_END = .;
        boot_TEXT_SIZE = ABSOLUTE(boot_TEXT_END - boot_TEXT_START);
        boot_DATA_START = .;
        build/asm/boot.s.o(.data);
        . = ALIGN(., 1);
        boot_DATA_END = .;
        boot_DATA_SIZE = ABSOLUTE(boot_DATA_END - boot_DATA_START);
        boot_RODATA_START = .;
        build/asm/boot.s.o(.rodata);
        . = ALIGN(., 1);
        boot_RODATA_END = .;
        boot_RODATA_SIZE = ABSOLUTE(boot_RODATA_END - boot_RODATA_START);
    }
    boot_bss_VRAM = ADDR(.boot_bss);
    .boot_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        boot_BSS_START = .;
        build/asm/boot.s.o(.bss);
        . = ALIGN(., 1);
        boot_BSS_END = .;
        boot_BSS_SIZE = ABSOLUTE(boot_BSS_END - boot_BSS_START);
    }
    __romPos += SIZEOF(.boot);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 1);
    boot_ROM_END = __romPos;
    boot_VRAM_END = .;

    __romPos = 0x10F4;

    rodata_a_ROM_START = __romPos;
    rodata_a_VRAM = ADDR(.rodata_a);
    .rodata_a 0x800004F4 : AT(rodata_a_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        rodata_a_DATA_START = .;
        build/asm/data/rodata_a.data.s.o(.data);
        . = ALIGN(., 1);
        rodata_a_DATA_END = .;
        rodata_a_DATA_SIZE = ABSOLUTE(rodata_a_DATA_END - rodata_a_DATA_START);
    }
    __romPos += SIZEOF(.rodata_a);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 1);
    rodata_a_ROM_END = __romPos;
    rodata_a_VRAM_END = .;

    __romPos = 0x9840;

    idle_ROM_START = __romPos;
    idle_VRAM = ADDR(.idle);
    .idle 0x80008C40 : AT(idle_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        idle_TEXT_START = .;
        build/asm/idle.s.o(.text);
        . = ALIGN(., 1);
        idle_TEXT_END = .;
        idle_TEXT_SIZE = ABSOLUTE(idle_TEXT_END - idle_TEXT_START);
        idle_DATA_START = .;
        build/asm/idle.s.o(.data);
        build/asm/data/pad8.data.s.o(.data);
        . = ALIGN(., 1);
        idle_DATA_END = .;
        idle_DATA_SIZE = ABSOLUTE(idle_DATA_END - idle_DATA_START);
        idle_RODATA_START = .;
        build/asm/idle.s.o(.rodata);
        . = ALIGN(., 1);
        idle_RODATA_END = .;
        idle_RODATA_SIZE = ABSOLUTE(idle_RODATA_END - idle_RODATA_START);
    }
    idle_bss_VRAM = ADDR(.idle_bss);
    .idle_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        idle_BSS_START = .;
        build/asm/idle.s.o(.bss);
        . = ALIGN(., 1);
        idle_BSS_END = .;
        idle_BSS_SIZE = ABSOLUTE(idle_BSS_END - idle_BSS_START);
    }
    __romPos += SIZEOF(.idle);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 1);
    idle_ROM_END = __romPos;
    idle_VRAM_END = .;

    __romPos = 0x9850;

    main_ROM_START = __romPos;
    main_VRAM = ADDR(.main);
    .main 0x80008C50 : AT(main_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        main_TEXT_START = .;
        build/asm/code.s.o(.text);
        . = ALIGN(., 1);
        main_TEXT_END = .;
        main_TEXT_SIZE = ABSOLUTE(main_TEXT_END - main_TEXT_START);
        main_DATA_START = .;
        build/asm/code.s.o(.data);
        . = ALIGN(., 1);
        main_DATA_END = .;
        main_DATA_SIZE = ABSOLUTE(main_DATA_END - main_DATA_START);
        main_RODATA_START = .;
        build/asm/code.s.o(.rodata);
        . = ALIGN(., 1);
        main_RODATA_END = .;
        main_RODATA_SIZE = ABSOLUTE(main_RODATA_END - main_RODATA_START);
    }
    main_bss_VRAM = ADDR(.main_bss);
    .main_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        main_BSS_START = .;
        build/asm/code.s.o(.bss);
        . = ALIGN(., 1);
        main_BSS_END = .;
        main_BSS_SIZE = ABSOLUTE(main_BSS_END - main_BSS_START);
    }
    __romPos += SIZEOF(.main);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 1);
    main_ROM_END = __romPos;
    main_VRAM_END = .;

    __romPos = 0x88910;

    ucode_data_ROM_START = __romPos;
    ucode_data_VRAM = ADDR(.ucode_data);
    .ucode_data 0x80087D10 : AT(ucode_data_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        ucode_data_DATA_START = .;
        build/asm/data/ucode_data.data.s.o(.data);
        . = ALIGN(., 1);
        ucode_data_DATA_END = .;
        ucode_data_DATA_SIZE = ABSOLUTE(ucode_data_DATA_END - ucode_data_DATA_START);
    }
    ucode_data_bss_VRAM = ADDR(.ucode_data_bss);
    .ucode_data_bss (NOLOAD) : SUBALIGN(4)
    {
        FILL(0x00000000);
        ucode_data_BSS_START = .;
        build/asm/data/992F0.bss.s.o(.bss);
        . = ALIGN(., 1);
        ucode_data_BSS_END = .;
        ucode_data_BSS_SIZE = ABSOLUTE(ucode_data_BSS_END - ucode_data_BSS_START);
    }
    __romPos += SIZEOF(.ucode_data);
    __romPos = ALIGN(__romPos, 16);
    . = ALIGN(., 1);
    ucode_data_ROM_END = __romPos;
    ucode_data_VRAM_END = .;

    __romPos = 0x992F0;

    assets_audio_ROM_START = __romPos;
    assets_audio_VRAM = ADDR(.assets_audio);
    .assets_audio 0x90000000 : AT(assets_audio_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        assets_audio_DATA_START = .;
        build/assets/assets_audio.bin.o(.data);
        assets_audio_DATA_END = .;
        assets_audio_DATA_SIZE = ABSOLUTE(assets_audio_DATA_END - assets_audio_DATA_START);
    }
    __romPos += SIZEOF(.assets_audio);
    assets_audio_ROM_END = __romPos;
    assets_audio_VRAM_END = .;

    __romPos = 0x3C0000;

    assets_rest_ROM_START = __romPos;
    assets_rest_VRAM = ADDR(.assets_rest);
    .assets_rest 0x90400000 : AT(assets_rest_ROM_START) SUBALIGN(4)
    {
        FILL(0x00000000);
        assets_rest_DATA_START = .;
        build/assets/assets_rest.bin.o(.data);
        assets_rest_DATA_END = .;
        assets_rest_DATA_SIZE = ABSOLUTE(assets_rest_DATA_END - assets_rest_DATA_START);
    }
    __romPos += SIZEOF(.assets_rest);
    assets_rest_ROM_END = __romPos;
    assets_rest_VRAM_END = .;

    /DISCARD/ :
    {
        *(*);
    }
}
