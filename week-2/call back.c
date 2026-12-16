
#include <stdio.h>
#include <string.h>

// Function declaration
void led_on(void);
void led_off(void);
void show_status(void);
void show_help(void);

// Function implementations
void led_on(void)
{
    printf("LED is ON\n");
}

void led_off(void)
{
    printf("LED is OFF\n");
}

void show_status(void)
{
    printf("System is running normally\n");
}

void show_help(void)
{
    printf("\nAvailable commands:\n");
    printf("led_on  - Turn LED ON\n");
    printf("led_off - Turn LED OFF\n");
    printf("status  - Show system status\n");
    printf("help    - Show available commands\n");
    printf("exit    - Exit program\n");
}

// Structure containing command and function pointer
typedef struct
{
    const char *name;
    void (*function)(void);
} Command;

// Command table
Command commands[] =
{
    {"led_on", led_on},
    {"led_off", led_off},
    {"status", show_status},
    {"help", show_help}
};

// Calculate number of commands
#define COMMAND_COUNT \
    (sizeof(commands) / sizeof(commands[0]))

// Command handler
void execute_command(const char *input)
{
    for (int i = 0; i < COMMAND_COUNT; i++)
    {
        if (strcmp(input, commands[i].name) == 0)
        {
            commands[i].function();
            return;
        }
    }

    printf("Unknown command: %s\n", input);
    printf("Type 'help' to see available commands.\n");
}

int main(void)
{
    char input[50];

    printf("===== EMBEDDED COMMAND HANDLER =====\n");
    printf("Type 'help' to see commands.\n");

    while (1)
    {
        printf("\nEnter command: ");

        if (fgets(input, sizeof(input), stdin) == NULL)
        {
            break;
        }

        // Remove newline character
        input[strcspn(input, "\n")] = '\0';

        if (strcmp(input, "exit") == 0)
        {
            printf("Exiting command handler...\n");
            break;
        }

        execute_command(input);
    }

    return 0;
}
