
#include <stdio.h>
#include <stdint.h>

#define SET_BIT(reg, n)     ((reg) |= (1U << (n)))

#define CLEAR_BIT(reg, n)   ((reg) &= ~(1U << (n)))

#define TOGGLE_BIT(reg, n)  ((reg) ^= (1U << (n)))

#define READ_BIT(reg, n)    (((reg) >> (n)) & 1U)

#define WRITE_BITS_4_6(reg, value)          \
    ((reg) = ((reg) & ~(0x07U << 4)) |      \
             (((value) & 0x07U) << 4))

void print_binary(uint32_t num)
{
    for (int i = 31; i >= 0; i--)
    {
        printf("%u", (unsigned)((num >> i) & 1U));

        if (i % 4 == 0)
        {
            printf(" ");
        }
    }

    printf("\n");
}

int main(void)
{
    uint32_t reg = 0;

    printf("Initial value:\n");
    print_binary(reg);

    SET_BIT(reg, 2);
    printf("\nAfter SET_BIT(reg, 2):\n");
    print_binary(reg);

    CLEAR_BIT(reg, 2);
    printf("\nAfter CLEAR_BIT(reg, 2):\n");
    print_binary(reg);


    TOGGLE_BIT(reg, 3);
    printf("\nAfter TOGGLE_BIT(reg, 3):\n");
    print_binary(reg);

    
    printf("\nREAD_BIT(reg, 3) = %u\n",
           (unsigned)READ_BIT(reg, 3));

    // Write value 5 into bits 4-6
    WRITE_BITS_4_6(reg, 5);
    printf("\nAfter writing 5 into bits 4-6:\n");
    print_binary(reg);

    return 0;
}
