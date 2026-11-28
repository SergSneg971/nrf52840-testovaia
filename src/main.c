#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/usb/usb_device.h>
#include <stdio.h>

static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));
static const struct device *gpio1 = DEVICE_DT_GET(DT_NODELABEL(gpio1));

struct test_pin {
    const char *name;
    const struct device *port;
    uint8_t pin;
    int active_level;
    int flashes;
};

int main(void)
{
    /* Запуск USB COM-порта (как в координаторе) */
    usb_enable(NULL);

    /* Настраиваем D7 (P0.11) с подтяжкой вверх для проверки кнопки сброса */
    gpio_pin_configure(gpio0, 11, GPIO_INPUT | GPIO_PULL_UP);

    struct test_pin candidates[] = {
        { "P0.15 ACTIVE_HIGH", gpio0, 15, 1, 1 },
        { "P0.15 ACTIVE_LOW",  gpio0, 15, 0, 2 },
        { "P1.10 ACTIVE_HIGH", gpio1, 10, 1, 3 },
        { "P1.10 ACTIVE_LOW",  gpio1, 10, 0, 4 },
        { "P0.13 ACTIVE_HIGH", gpio0, 13, 1, 5 },
        { "P0.13 ACTIVE_LOW",  gpio0, 13, 0, 6 },
    };

    while (1) {
        for (int p = 0; p < 6; p++) {
            int d7 = gpio_pin_get(gpio0, 11);
            printf("Проверяю (%d вспышек): %s | D7 (P0.11) = %d %s\r\n",
                   candidates[p].flashes,
                   candidates[p].name,
                   d7,
                   (d7 == 0) ? "[ЗАМКНУТ НА GND!]" : "");

            gpio_pin_configure(candidates[p].port, candidates[p].pin, GPIO_OUTPUT);
            gpio_pin_set(candidates[p].port, candidates[p].pin, !candidates[p].active_level);
            k_msleep(300);

            for (int f = 0; f < candidates[p].flashes; f++) {
                gpio_pin_set(candidates[p].port, candidates[p].pin, candidates[p].active_level);
                k_msleep(200);
                gpio_pin_set(candidates[p].port, candidates[p].pin, !candidates[p].active_level);
                k_msleep(200);
            }

            k_msleep(1500);
        }
    }

    return 0;
}
