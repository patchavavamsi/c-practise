
#include <stdio.h>
#include <stdint.h>

// SHT31 CRC-8
// Polynomial = 0x31
// Initial value = 0xFF
uint8_t sht31_crc8(const uint8_t *data, uint8_t length)
{
    uint8_t crc = 0xFF;

    for (uint8_t i = 0; i < length; i++)
    {
        crc ^= data[i];

        for (uint8_t bit = 0; bit < 8; bit++)
        {
            if (crc & 0x80)
            {
                crc = (uint8_t)((crc << 1) ^ 0x31);
            }
            else
            {
                crc = (uint8_t)(crc << 1);
            }
        }
    }

    return crc;
}

// Combine two bytes into uint16_t
uint16_t combine_bytes(uint8_t msb, uint8_t lsb)
{
    return ((uint16_t)msb << 8) | lsb;
}

// Float conversion
float temperature_float(uint16_t raw_temp)
{
    return -45.0f +
           (175.0f * raw_temp / 65535.0f);
}

float humidity_float(uint16_t raw_humidity)
{
    return 100.0f * raw_humidity / 65535.0f;
}

// Integer conversion: result in hundredths
int32_t temperature_integer(uint16_t raw_temp)
{
    return -4500 +
        (int32_t)((17500U * (uint32_t)raw_temp
                   + 32767U) / 65535U);
}

uint32_t humidity_integer(uint16_t raw_humidity)
{
    return (10000U * (uint32_t)raw_humidity
            + 32767U) / 65535U;
}

// Print a signed value stored in hundredths
void print_temperature_integer(int32_t value)
{
    long fraction = value % 100;

    if (fraction < 0)
        fraction = -fraction;

    printf("%ld.%02ld C\n",
           (long)(value / 100), fraction);
}

void print_humidity_integer(uint32_t value)
{
    printf("%lu.%02lu %%RH\n",
           (unsigned long)(value / 100),
           (unsigned long)(value % 100));
}

// Check both CRC values and convert only valid data
int process_sht31_data(uint8_t data[6])
{
    uint8_t calculated_temp_crc;
    uint8_t calculated_humidity_crc;

    // CRC for temperature bytes 0 and 1
    calculated_temp_crc = sht31_crc8(data, 2);

    // CRC for humidity bytes 3 and 4
    calculated_humidity_crc = sht31_crc8(&data[3], 2);

    printf("\nTemperature CRC: received 0x%02X, calculated 0x%02X\n",
           (unsigned)data[2],
           (unsigned)calculated_temp_crc);

    printf("Humidity CRC:    received 0x%02X, calculated 0x%02X\n",
           (unsigned)data[5],
           (unsigned)calculated_humidity_crc);

    // Reject data if either CRC is incorrect
    if (calculated_temp_crc != data[2] ||
        calculated_humidity_crc != data[5])
    {
        printf("\nERROR: CRC check failed!\n");
        printf("Sensor reading rejected.\n");

        return 0;
    }

    printf("\nCRC check passed!\n");

    // Combine raw bytes
    uint16_t raw_temp = combine_bytes(data[0], data[1]);
    uint16_t raw_humidity = combine_bytes(data[3], data[4]);

    // Float calculations
    float temp_f = temperature_float(raw_temp);
    float humidity_f = humidity_float(raw_humidity);

    // Integer calculations
    int32_t temp_i = temperature_integer(raw_temp);
    uint32_t humidity_i = humidity_integer(raw_humidity);

    printf("\n===== FLOAT CONVERSION =====\n");
    printf("Temperature: %.2f C\n", temp_f);
    printf("Humidity:    %.2f %%RH\n", humidity_f);

    printf("\n===== INTEGER CONVERSION =====\n");
    printf("Temperature: ");
    print_temperature_integer(temp_i);

    printf("Humidity:    ");
    print_humidity_integer(humidity_i);

    return 1;
}

int main(void)
{
    // CRC test from SHT31 datasheet
    uint8_t test_data[2] = {0xBE, 0xEF};

    uint8_t test_crc = sht31_crc8(test_data, 2);

    printf("===== CRC TEST =====\n");
    printf("Data: BE EF\n");
    printf("Calculated CRC: 0x%02X\n",
           (unsigned)test_crc);

    if (test_crc == 0x92)
        printf("CRC test PASSED!\n");
    else
        printf("CRC test FAILED!\n");

    // Example six-byte SHT31 measurement
    uint8_t sensor_data[6] =
    {
        0x75, 0x30, 0x00,  // Temperature MSB, LSB, CRC
        0x9C, 0x40, 0x00   // Humidity MSB, LSB, CRC
    };

    // Simulate valid CRC bytes for this example frame
    sensor_data[2] = sht31_crc8(sensor_data, 2);
    sensor_data[5] = sht31_crc8(&sensor_data[3], 2);

    printf("\n===== VALID SENSOR READING =====\n");
    process_sht31_data(sensor_data);

    // Intentionally damage humidity CRC
    sensor_data[5] ^= 0x01;

    printf("\n===== INVALID SENSOR READING =====\n");
    process_sht31_data(sensor_data);

    return 0;
}
