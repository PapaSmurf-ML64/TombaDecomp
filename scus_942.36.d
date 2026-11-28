build/scus_942.36.elf: \
    build/asm/header.o \
    build/asm/data/800.rodata.o \
    build/asm/6BB0.o \
    build/asm/data/67638.data.o
build/asm/header.o:
build/asm/data/800.rodata.o:
build/asm/6BB0.o:
build/asm/data/67638.data.o:
-include build/asm/header.d build/asm/data/800.rodata.d build/asm/6BB0.d build/asm/data/67638.data.d
