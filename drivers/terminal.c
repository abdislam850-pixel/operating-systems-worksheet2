#include "terminal.h"
#include "input_buffer.h"
#include "frame_buffer.h"

static int equals(const char *a, const char *b)
{
    while (*a && *a == *b)
    {
        a++;
        b++;
    }

    return *a == *b;
}

void terminal_run(void)
{
    char line[128];

    fb_set_color(15, 0);
    fb_clear();
    fb_write("Welcome to Tiny OS Terminal\n");
    fb_write("Type help for available commands.\n\n");

    while (1)
    {
        fb_write("tinyos> ");
        readline(line, sizeof(line));

        char *command = line;

        while (*command == ' ')
            command++;

        if (*command == '\0')
            continue;

        char *args = command;

        while (*args && *args != ' ')
            args++;

        if (*args)
            *args++ = '\0';

        while (*args == ' ')
            args++;

        if (equals(command, "help"))
        {
            fb_write("Available commands:\n");
            fb_write("help    - Show commands\n");
            fb_write("echo    - Display text\n");
            fb_write("clear   - Clear screen\n");
            fb_write("version - Show OS version\n");
        }
        else if (equals(command, "echo"))
        {
            fb_write(args);
            fb_putchar('\n');
        }
        else if (equals(command, "clear"))
        {
            fb_clear();
        }
        else if (equals(command, "version"))
        {
            fb_write("Tiny OS version 1.0\n");
        }
        else
        {
            fb_write("Unknown command: ");
            fb_write(command);
            fb_putchar('\n');
        }
    }
}
