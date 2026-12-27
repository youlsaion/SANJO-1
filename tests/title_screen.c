/* Run the upstream LCD protocol checks against the branded loader, then capture it. */
#include <stdlib.h>
#define main screen_checks
#include "ldr_screen_test.c"
#undef main

static void capture(const char *name)
{
    FILE *f = fopen(name, "wb");
    if (!f || fwrite(frame, sizeof frame, 1, f) != 1 || fclose(f))
        exit(1);
}

int main(int argc, char **argv)
{
    (void)argv;
    if (argc == 1)
        return screen_checks();
    ldr_screen_init();
    ldr_screen_progress(42, 100);
    if (scr_pc != 42 || frame[62][120] == SCR_BG)
        return 1;
    capture("update.raw");
    ticks(SCR_LOST_POLLS);
    if (scr_state != 1 || scr_pc != 42)
        return 1;
    capture("lost.raw");
    ldr_screen_heard();
    ldr_screen_progress(100, 100);
    ldr_screen_done();
    if (scr_state != 2 || scr_pc != 100)
        return 1;
    capture("done.raw");
    return 0;
}
