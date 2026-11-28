#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/usb/usb_device.h>
#include <zephyr/drivers/uart.h>
#include <stdio.h>

static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));
static const struct device *gpio1 = DEVICE_DT_GET(DT_NODELABEL(gpio1));

/* Список возможных пинов светодиода на клонах SuperMini / Nice!Nano */
struct test_pin {
    const char *name;
    const struct device *port;
    uint8_t pin;
};

int main(void)
{
    /* Запуск USB COM-порта */
    usb_enable(NULL);

    struct test_pin candidates[] = {
        { "P0.15 (стандарт LED)", gpio0, 15 },
        { "P1.10 (альт. LED)",    gpio1, 10 },
        { "P0.06 (TX/LED)",       gpio0, 6  },
        { "P0.08 (RX/LED)",       gpio0, 8  },
    };

    /* Включаем P0.13 (VCC_EN на некоторых версиях SuperMini) */
    gpio_pin_configure(gpio0, 13, GPIO_OUTPUT_ACTIVE);

    /* Настраиваем D7 (P0.11) с подтяжкой вверх для проверки замыкания на GND */
    gpio_pin_configure(gpio0, 11, GPIO_INPUT | GPIO_PULL_UP);

    for (int i = 0; i < 4; i++) {
        gpio_pin_configure(candidates[i].port, candidates[i].pin, GPIO_OUTPUT_INACTIVE);
    }

    int step = 0;
    while (1) {
        int idx = step % 4;
        int state = (step / 4) % 2; /* Сначала подаем 1 (HIGH), затем 0 (LOW) */

        /* Выключаем все остальные в противоположное состояние */
        for (int i = 0; i < 4; i++) {
            gpio_pin_set(candidates[i].port, candidates[i].pin, !state);
        }
        gpio_pin_set(candidates[idx].port, candidates[idx].pin, state);

        int d7_val = gpio_pin_get(gpio0, 11);

        printf("TEST: Pin %s -> level %d | D7 (P0.11) = %d %s\r\n",
               candidates[idx].name,
               state,
               d7_val,
               (d7_val == 0) ? "[ЗАМКНУТ НА GND!]" : "");

        step++;
        k_msleep(1000);
    }

    return 0;
}
