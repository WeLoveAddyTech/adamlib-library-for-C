
#include <stdio.h>
#include <stdlib.h>
#include <adamlib.h>

int main(void)
{
    printf("================================\n");
    printf("         AdamLib Example\n");
    printf("================================\n\n");

    // String input
    char *name = get_text("Enter your name: ");

    if (name == NULL)
    {
        printf("Memory allocation error.\n");
        return 1;
    }

    // Integer input
    int age = get_int("Enter your age: ");

    // Float input
    float height = get_float("Enter your height (m): ");

    // Display results
    printf("\n========== RESULTS =============\n");
    printf("Name:   %s\n", name);
    printf("Age:    %d\n", age);
    printf("Height: %.2f m\n", height);
    printf("================================\n");

    // Free allocated memory
    free(name);

    return 0;
}
