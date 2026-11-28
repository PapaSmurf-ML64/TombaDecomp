void func_80016F5C(unsigned int *ot)
{
    int n = 0x327;
    unsigned int *p = (unsigned int *)((unsigned int)ot & 0xFFFFFF);
    unsigned int *start;

    while (1) {
        if (*p != (unsigned int)(p - 1)) {
            if (n-- == 0) return;
            p--;
            continue;
        }
        if (n-- == 0) return;
        start = p;
        p--;
        while (*p == (unsigned int)(p - 1)) {
            if (n-- == 0) return;
            p = (unsigned int *)*p;
        }
        *start = (unsigned int)p;
        if (n-- == 0) return;
        p--;
    }
}
