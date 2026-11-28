#include <zephyr/kernel.h>
#include <zephyr/device.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/usb/usb_device.h>
#include <stdio.h>

static const struct gpio_dt_spec led_spec = GPIO_DT_SPEC_GET(DT_ALIAS(led0), gpios);
static const struct device *gpio0 = DEVICE_DT_GET(DT_NODELABEL(gpio0));

int main(void)
{
    usb_enable(NULL);

    gpio_pin_configure_dt(&led_spec, GPIO_OUTPUT_INACTIVE);
    /* D7 (P0.11) с подтяжкой вверх для проверки кнопки сброса */
    gpio_pin_configure(gpio0, 11, GPIO_INPUT | GPIO_PULL_UP);

    int count = 0;
    while (1) {
        gpio_pin_toggle_dt(&led_spec);
        int d7 = gpio_pin_get(gpio0, 11);

        printf("[%d] LED P0.15 toggle | D7 (P0.11) = %d %s\r\n",
               count++,
               d7,
               (d7 == 0) ? "[D7 ЗАМКНУТ НА GND!]" : "");

        k_msleep(500);
    }

    return 0;
}
