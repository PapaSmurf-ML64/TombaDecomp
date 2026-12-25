/* Hand-maintained symbols for calls in the common stage dispatchers.
 * In areas where a callback is unreachable its address can fall inside
 * another function or jump table. Prefer the real symbol when present. */
PROVIDE(func_80115214 = 0x80115214);
PROVIDE(func_80115274 = 0x80115274);
PROVIDE(func_801155A8 = 0x801155A8);
PROVIDE(func_80115608 = 0x80115608);
PROVIDE(func_801158DC = 0x801158DC);
PROVIDE(func_80115C70 = 0x80115C70);
PROVIDE(func_80115D0C = 0x80115D0C);
PROVIDE(func_801160A0 = 0x801160A0);
PROVIDE(common_ApproachLinkedStopJp = 0x80121D5C);
