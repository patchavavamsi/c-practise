
#include <stdio.h>
#include <stdint.h>

// Normal GPIO register
uint32_t gpio_register = 0;

// Structure using bit fields
struct GPIO
{
    unsigned int pin0 : 1;
    unsigned int pin1 : 1;
    unsigned int pin2 : 1;
    unsigned int pin3 : 1;
    unsigned int pin4 : 1;
    unsigned int pin5 : 1;
    unsigned int pin6 : 1;
    unsigned int pin7 : 1;
};

struct GPIO gpio = {0};

// METHOD 1: Using uint32_t

// Set a GPIO pin
void gpio_set(uint32_t *reg, unsigned int pin)
{
    if (pin < 32)
    {
        *reg |= (1U << pin);
    }
}

// Clear a GPIO pin
void gpio_clear(uint32_t *reg, unsigned int pin)
{
    if (pin < 32)
    {
        *reg &= ~(1U << pin);
    }
}

// Read a GPIO pin
unsigned int gpio_read(uint32_t reg, unsigned int pin)
{
    if (pin < 32)
    {
        return (reg >> pin) & 1U;
    }

    return 0;
}

// METHOD 2: Using bit fields

// Set a pin
void bitfield_set(unsigned int pin)
{
    switch (pin)
    {
        case 0: gpio.pin0 = 1; break;
        case 1: gpio.pin1 = 1; break;
        case 2: gpio.pin2 = 1; break;
        case 3: gpio.pin3 = 1; break;
        case 4: gpio.pin4 = 1; break;
        case 5: gpio.pin5 = 1; break;
        case 6: gpio.pin6 = 1; break;
        case 7: gpio.pin7 = 1; break;
        default: printf("Invalid pin\n");
    }
}

// Clear a pin
void bitfield_clear(unsigned int pin)
{
    switch (pin)
    {
        case 0: gpio.pin0 = 0; break;
        case 1: gpio.pin1 = 0; break;
        case 2: gpio.pin2 = 0; break;
        case 3: gpio.pin3 = 0; break;
        case 4: gpio.pin4 = 0; break;
        case 5: gpio.pin5 = 0; break;
        case 6: gpio.pin6 = 0; break;
        case 7: gpio.pin7 = 0; break;
        default: printf("Invalid pin\n");
    }
}

// Read a pin
unsigned int bitfield_read(unsigned int pin)
{
    switch (pin)
    {
        case 0: return gpio.pin0;
        case 1: return gpio.pin1;
        case 2: return gpio.pin2;
        case 3: return gpio.pin3;
        case 4: return gpio.pin4;
        case 5: return gpio.pin5;
        case 6: return gpio.pin6;
        case 7: return gpio.pin7;
        default:
            printf("Invalid pin\n");
            return 0;
    }
}

int main(void)
{
    unsigned int pin = 3;

    // Test Method 1
    printf("===== METHOD 1: uint32_t =====\n");

    printf("Initial register: %u\n", gpio_register);

    gpio_set(&gpio_register, pin);

    printf("After setting pin %u: %u\n",
           pin, gpio_register);

    printf("Reading pin %u: %u\n",
           pin, gpio_read(gpio_register, pin));

    gpio_clear(&gpio_register, pin);

    printf("After clearing pin %u: %u\n",
           pin, gpio_register);

    // Test Method 2
    printf("\n===== METHOD 2: BIT FIELDS =====\n");

    bitfield_set(pin);

    printf("After setting pin %u: %u\n",
           pin, bitfield_read(pin));

    bitfield_clear(pin);

    printf("After clearing pin %u: %u\n",
           pin, bitfield_read(pin));

    return 0;
}
