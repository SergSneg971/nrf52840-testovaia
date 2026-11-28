#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>

static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));
static const struct device *gpio1 = DEVICE_DT_GET(DT_NODELABEL(gpio1));

static void blink_pin(const struct device *port, uint8_t pin, int active_level, int count)
{
    gpio_pin_configure(port, pin, GPIO_OUTPUT);
    gpio_pin_set(port, pin, !active_level);
    k_msleep(400);

    for (int i = 0; i < count; i++) {
        gpio_pin_set(port, pin, active_level);
        k_msleep(200);
        gpio_pin_set(port, pin, !active_level);
        k_msleep(200);
    }
    k_msleep(2000);
}

int main(void)
{
    while (1) {
        /* 1 вспышка = P0.15 HIGH */
        blink_pin(gpio0, 15, 1, 1);
        /* 2 вспышки = P0.15 LOW */
        blink_pin(gpio0, 15, 0, 2);
        /* 3 вспышки = P1.10 HIGH */
        blink_pin(gpio1, 10, 1, 3);
        /* 4 вспышки = P1.10 LOW */
        blink_pin(gpio1, 10, 0, 4);
        /* 5 вспышек = P0.13 HIGH (на некоторых клонах LED висит прямо на P0.13!) */
        blink_pin(gpio0, 13, 1, 5);
        /* 6 вспышек = P0.13 LOW */
        blink_pin(gpio0, 13, 0, 6);
        /* 7 вспышек = P0.06 LOW (TX LED) */
        blink_pin(gpio0, 6, 0, 7);
    }

    return 0;
}
