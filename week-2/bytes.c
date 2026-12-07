
#include <stdio.h>
#include <stdint.h>

// Combine MSB and LSB
uint16_t combine_bytes(uint8_t msb, uint8_t lsb)
{
    return ((uint16_t)msb << 8) | lsb;
}

// Split uint32_t into four bytes
void split_bytes(uint32_t value)
{
    uint8_t b1 = (value >> 24) & 0xFFU;
    uint8_t b2 = (value >> 16) & 0xFFU;
    uint8_t b3 = (value >> 8) & 0xFFU;
    uint8_t b4 = value & 0xFFU;

    printf("Byte 1 (MSB): 0x%02X\n", (unsigned)b1);
    printf("Byte 2:       0x%02X\n", (unsigned)b2);
    printf("Byte 3:       0x%02X\n", (unsigned)b3);
    printf("Byte 4 (LSB): 0x%02X\n", (unsigned)b4);
}

// Union for endian detection
union EndianTest
{
    uint32_t number;
    uint8_t bytes[4];
};

int main(void)
{
    // Task 1: Combine two bytes
    uint8_t msb = 0x12;
    uint8_t lsb = 0x34;

    uint16_t result = combine_bytes(msb, lsb);

    printf("===== COMBINE BYTES =====\n");
    printf("MSB = 0x%02X\n", (unsigned)msb);
    printf("LSB = 0x%02X\n", (unsigned)lsb);
    printf("Combined value = 0x%04X\n", (unsigned)result);

    // Task 2: Split four bytes
    uint32_t value = 0x12345678U;

    printf("\n===== SPLIT BYTES =====\n");
    printf("Original value = 0x%08X\n", (unsigned)value);

    split_bytes(value);

    // Task 3: Check endianness
    union EndianTest test;

    test.number = 0x01020304U;

    printf("\n===== ENDIAN DETECTION =====\n");

    printf("Memory bytes: ");

    for (int i = 0; i < 4; i++)
    {
        printf("%02X ", (unsigned)test.bytes[i]);
    }

    printf("\n");

    if (test.bytes[0] == 0x04)
    {
        printf("Your PC is Little Endian\n");
    }
    else if (test.bytes[0] == 0x01)
    {
        printf("Your PC is Big Endian\n");
    }
    else
    {
        printf("Unknown byte order\n");
    }

    return 0;
}