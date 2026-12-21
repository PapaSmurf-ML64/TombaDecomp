extern int prnt(int stream, const char *format, char *args);

/* Forward formatted output to stream 1, spilling register arguments to their home slots. */
int printf(const char *fmt, int a1, int a2, int a3) {
    /* Taking each register argument's address spills a0..a3 into the caller home area for prnt. */
    (void)&fmt;
    (void)&a1;
    (void)&a2;
    (void)&a3;
    return prnt(1, fmt, (char *)&a1);
}
