#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));
static const struct device *gpio1 = DEVICE_DT_GET(DT_NODELABEL(gpio1));

static void blink_pin(const struct device *port, uint8_t pin, int active_level, int count)
{
    gpio_pin_configure(port, pin, GPIO_OUTPUT);
    gpio_pin_set(port, pin, !active_level); /* Гасим */
    k_msleep(500);

    for (int i = 0; i < count; i++) {
        gpio_pin_set(port, pin, active_level);  /* Включаем */
        k_msleep(250);
        gpio_pin_set(port, pin, !active_level); /* Выключаем */
        k_msleep(250);
    }
    k_msleep(2500); /* Длинная пауза 2.5 сек после серии вспышек */
}

int main(void)
{
    /* Включаем питание VCC_EN (P0.13) */
    gpio_pin_configure(gpio0, 13, GPIO_OUTPUT_ACTIVE);

    while (1) {
        /* 1 вспышка = P0.15 ACTIVE_HIGH */
        blink_pin(gpio0, 15, 1, 1);

        /* 2 вспышки = P0.15 ACTIVE_LOW */
        blink_pin(gpio0, 15, 0, 2);

        /* 3 вспышки = P1.10 ACTIVE_HIGH */
        blink_pin(gpio1, 10, 1, 3);

        /* 4 вспышки = P1.10 ACTIVE_LOW */
        blink_pin(gpio1, 10, 0, 4);
    }

    return 0;
}
