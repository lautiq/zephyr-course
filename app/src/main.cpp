#include <zephyr/kernel.h>
#include <zephyr/drivers/gpio.h>
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

/* LED */
#define LED_NODE DT_ALIAS(led0)
static const struct gpio_dt_spec led = GPIO_DT_SPEC_GET(LED_NODE, gpios);

/* BUTTON */
#define BUTTON_NODE DT_ALIAS(sw0)
static const struct gpio_dt_spec button = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);

/* Semaphore */
K_SEM_DEFINE(button_sem, 0, 1);

/* Callback */
static struct gpio_callback button_cb_data;

/* ISR */
void button_pressed(const struct device *dev,
                    struct gpio_callback *cb,
                    uint32_t pins)
{
    k_sem_give(&button_sem);
}

/* Thread */
void led_thread(void)
{
    bool led_state = false;

    while (1) {
        k_sem_take(&button_sem, K_FOREVER);

        led_state = !led_state;
        gpio_pin_set_dt(&led, led_state);

        LOG_INF("Button pressed -> LED %s", led_state ? "ON" : "OFF");
    }
}

int main(void)
{
    if (!gpio_is_ready_dt(&led) || !gpio_is_ready_dt(&button)) {
        return 0;
    }

    /* LED config */
    gpio_pin_configure_dt(&led, GPIO_OUTPUT_INACTIVE);

    /* Button config */
    gpio_pin_configure_dt(&button, GPIO_INPUT);
    gpio_pin_interrupt_configure_dt(&button, GPIO_INT_EDGE_TO_ACTIVE);

    gpio_init_callback(&button_cb_data, button_pressed, BIT(button.pin));
    gpio_add_callback(button.port, &button_cb_data);

    LOG_INF("System ready. Press button.");

    /* Launch thread (simple version: call directly) */
    led_thread();

    return 0;
}