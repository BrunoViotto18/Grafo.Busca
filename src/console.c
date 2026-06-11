#include <stdio.h>
#include "console.h"

void console_clear()
{
    printf("\033[2J\033[H");
    fflush(stdout);
}

void console_wait_for_enter()
{
    int character;

    fputs("Press Enter to continue...", stdout);
    fflush(stdout);

    while ((character = getchar()) != '\n' && character != EOF)
    {
    }
}
