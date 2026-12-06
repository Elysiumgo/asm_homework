#include <stdio.h>
#include <dos.h>
#include <limits.h>

/* Open Watcom 16-bit DOS. The compiler saves registers and emits IRET. */
static volatile unsigned overflow_count;
static void (__interrupt __far *old_int4)(void);

static void __interrupt __far overflow_handler(void)
{
    /* No printf/DOS calls inside the ISR; report after returning to C. */
    ++overflow_count;
}

static int checked_add(int a, int b, int *result)
{
    unsigned before = overflow_count;
    int wrapped;
    __asm {
        mov ax,a
        add ax,b
        into
        mov wrapped,ax
    }
    if (overflow_count != before)
        return 0;
    *result = wrapped;
    return 1;
}

int main(void)
{
    static const int cases[][2] = {
        {100,200}, {32767,1}, {-32768,-1}, {-100,50},
        {32767,0}, {-32768,0}, {-1,1}, {20000,20000}
    };
    unsigned i;
    int result;
    int failures = 0;
    void (__interrupt __far *restored)(void);
    old_int4 = _dos_getvect(4);
    _dos_setvect(4, overflow_handler);
    puts("INT 4 / INTO checked signed 16-bit addition");
    for (i=0; i<sizeof(cases)/sizeof(cases[0]); ++i) {
        int ok = checked_add(cases[i][0], cases[i][1], &result);
        long expected = (long)cases[i][0] + (long)cases[i][1];
        printf("%d + %d = ", cases[i][0], cases[i][1]);
        if (ok) printf("%d\n",result);
        else puts("OVERFLOW (result rejected)");
        if (ok != (expected >= INT_MIN && expected <= INT_MAX)) ++failures;
        if (ok && result != expected) ++failures;
    }
    _dos_setvect(4, old_int4);
    restored = _dos_getvect(4);
    if (restored != old_int4) ++failures;
    printf("Overflow interrupts: %u (expected 3)\n",overflow_count);
    printf("Original INT 4 restored: %s\n",restored == old_int4 ? "YES" : "NO");
    if (overflow_count != 3) ++failures;
    printf("Self-test: %s\n",failures ? "FAIL" : "PASS");
    return failures != 0;
}
