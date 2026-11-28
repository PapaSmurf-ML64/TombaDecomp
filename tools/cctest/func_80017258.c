typedef struct {
    unsigned short active;
    short pad2;
    int thread;
    char pad8[0x68];
} ThreadSlot; /* size 0x70 */

#define THREAD_SLOTS ((ThreadSlot *)0x801FD800)
extern void EnterCriticalSection(void);
extern void ExitCriticalSection(void);
extern int CloseTh(int);

void func_80017258(int idx)
{
    ThreadSlot *slot = &THREAD_SLOTS[idx];

    if (slot->active != 0) {
        slot->active = 0;
        EnterCriticalSection();
        CloseTh(THREAD_SLOTS[idx].thread);
        ExitCriticalSection();
    }
}
