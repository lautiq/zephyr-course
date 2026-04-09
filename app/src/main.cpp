#include <zephyr/drivers/gpio.h>
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#define LED_NODE DT_ALIAS(led0)

static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

int main(void)
{
    bool led_state = true;

    if (!gpio_is_ready_dt(&led)) {
        LOG_ERR("LED device not ready");
        return -1;
    }

    if (gpio_pin_configure_dt(&led, GPIO_OUTPUT_ACTIVE) < 0) {
        LOG_ERR("Failed to configure LED");
        return -1;
    }

#if CONFIG_LED_ADVANCED
    LOG_INF("Brightness: %d", CONFIG_LED_BRIGHTNESS);
    LOG_INF("Fade duration: %d ms", CONFIG_LED_FADE_DURATION);
#endif

    while (1) {
        if (gpio_pin_toggle_dt(&led) < 0) {
            LOG_ERR("Failed to toggle LED");
            return -1;
        }

        led_state = !led_state;

#if CONFIG_LED_DEBUG
        LOG_INF("LED state: %s", led_state ? "ON" : "OFF");
#endif

        k_msleep(CONFIG_LED_BLINK_TIME_MS);
    }

    return 0;
}