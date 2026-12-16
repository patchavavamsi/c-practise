
#include <stdio.h>
#include <stdint.h>

// Combine MSB and LSB into a 16-bit value
uint16_t combine_bytes(uint8_t msb, uint8_t lsb)
{
    return ((uint16_t)msb << 8) | lsb;
}

// Method 1: Float conversion
float temperature_float(uint16_t raw_temp)
{
    return -45.0f +
           (175.0f * raw_temp / 65535.0f);
}

float humidity_float(uint16_t raw_humidity)
{
    return 100.0f * raw_humidity / 65535.0f;
}

// Method 2: Integer conversion
// Result is stored in hundredths (0.01 units)

int32_t temperature_integer(uint16_t raw_temp)
{
    int32_t result;

    result = -4500 +
             (int32_t)((17500U * (uint32_t)raw_temp
                        + 32767U) / 65535U);

    return result;
}

uint32_t humidity_integer(uint16_t raw_humidity)
{
    uint32_t result;

    result = (10000U * (uint32_t)raw_humidity
              + 32767U) / 65535U;

    return result;
}

int main(void)
{
    // Example raw sensor bytes
    uint8_t temp_msb = 0x75;
    uint8_t temp_lsb = 0x30;

    uint8_t humidity_msb = 0x9C;
    uint8_t humidity_lsb = 0x40;

    // Combine the bytes
    uint16_t raw_temp =
        combine_bytes(temp_msb, temp_lsb);

    uint16_t raw_humidity =
        combine_bytes(humidity_msb, humidity_lsb);

    // Float calculations
    float temp_f = temperature_float(raw_temp);
    float humidity_f = humidity_float(raw_humidity);

    // Integer calculations
    int32_t temp_i = temperature_integer(raw_temp);
    uint32_t humidity_i = humidity_integer(raw_humidity);

    printf("===== RAW SENSOR DATA =====\n");

    printf("Raw temperature: 0x%04X (%u)\n",
           (unsigned)raw_temp, (unsigned)raw_temp);

    printf("Raw humidity:    0x%04X (%u)\n",
           (unsigned)raw_humidity,
           (unsigned)raw_humidity);

    printf("\n===== FLOAT CONVERSION =====\n");

    printf("Temperature: %.2f C\n", temp_f);
    printf("Humidity:    %.2f %%RH\n", humidity_f);

    printf("\n===== INTEGER CONVERSION =====\n");

    printf("Temperature: %ld.%02ld C\n",
           (long)(temp_i / 100),
           (long)(temp_i < 0
                  ? -(temp_i % 100)
                  : temp_i % 100));

    printf("Humidity:    %lu.%02lu %%RH\n",
           (unsigned long)(humidity_i / 100),
           (unsigned long)(humidity_i % 100));

    printf("\n===== COMPARISON =====\n");

    printf("Float temperature:  %.2f C\n", temp_f);
    printf("Integer temperature: %ld.%02ld C\n",
           (long)(temp_i / 100),
           (long)(temp_i < 0
                  ? -(temp_i % 100)
                  : temp_i % 100));

    printf("Float humidity:     %.2f %%RH\n", humidity_f);
    printf("Integer humidity:   %lu.%02lu %%RH\n",
           (unsigned long)(humidity_i / 100),
           (unsigned long)(humidity_i % 100));

    return 0;
}
