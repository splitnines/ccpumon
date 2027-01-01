#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <termios.h>
#include <unistd.h>

// Function to disable echo
static int echo_off(struct termios *passwd_old_settings)
{

    if (!isatty(STDIN_FILENO))
    {
        return EXIT_FAILURE;
    }

    struct termios passwd_new_settings;

    if (tcgetattr(STDIN_FILENO, passwd_old_settings) == -1)
    {
        perror("tcgetattr");
        return EXIT_FAILURE;
    }

    passwd_new_settings = *passwd_old_settings;
    passwd_new_settings.c_lflag &= ~ECHO;

    if (tcsetattr(STDIN_FILENO, TCSANOW, &passwd_new_settings) == -1)
    {
        perror("tcsetattr");
        return EXIT_FAILURE;
    }

    return EXIT_SUCCESS;
}

// Function to restore echo
static int echo_on(const struct termios *passwd_old_settings)
{

    if (!isatty(STDIN_FILENO))
    {
        return EXIT_FAILURE;
    }

    if (tcsetattr(STDIN_FILENO, TCSANOW, passwd_old_settings) == -1)
    {
        perror("tcsetattr");
    }

    return EXIT_SUCCESS;
}

extern int passwd(char *getpasswd, size_t passwd_size)
{

    struct termios passwd_old_setting;

    if (isatty(STDIN_FILENO))
    {
        fputs("Password:", stdout);
        fflush(stdout);

        if (echo_off(&passwd_old_setting) != 0)
        {
            fprintf(stderr, "echo_off() failed");
            return EXIT_FAILURE;
        }

        if (fgets(getpasswd, passwd_size, stdin) == NULL)
        {
            fputs("\nFailed to get getpasswd.\n", stderr);
            echo_on(&passwd_old_setting);
            return EXIT_FAILURE;
        }

        getpasswd[strcspn(getpasswd, "\n")] = '\0';
        echo_on(&passwd_old_setting);
        fputs("\n", stdout);
    }
    else
    {

        if (fgets(getpasswd, passwd_size, stdin) == NULL)
        {
            perror("Failed to get getpasswd\n");
            return EXIT_FAILURE;
        }

        getpasswd[strcspn(getpasswd, "\n")] = '\0';
    }

    return EXIT_SUCCESS;
}
