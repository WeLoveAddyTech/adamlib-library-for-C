
#include <stdio.h>
#include <stdlib.h>
#include <adamlib.h>

int main(void)
{
    printf("================================\n");
    printf("       AdamLib Input Tests\n");
    printf("================================\n\n");

    // Test get_text()
    printf("[TEST 1] get_text()\n");

    char *text = get_text("Enter a string: ");

    if (text == NULL)
    {
        printf("[FAIL] Memory allocation error.\n");
        return 1;
    }

    printf("[PASS] Received: %s\n\n", text);

    // Test get_num()
    printf("[TEST 2] get_num()\n");

    int num = get_int("Enter an integer: ");

    printf("[PASS] Received: %d\n\n", num);

    // Test get_float()
    printf("[TEST 3] get_float()\n");

    float decimal = get_float("Enter a float: ");

    printf("[PASS] Received: %.2f\n\n", decimal);

    printf("================================\n");
    printf("       Tests completed!\n");
    printf("================================\n");

    free(text);

    return 0;
}
