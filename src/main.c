#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/gpio.h"

#define BLINK_GPIO GPIO_NUM_2

void blink_task(void *pvParameter)
{
    // Reset the GPIO (releases any previous configuration)
    gpio_reset_pin(BLINK_GPIO);

    // Set the GPIO as a push‑pull output
    gpio_set_direction(BLINK_GPIO, GPIO_MODE_OUTPUT);

    while (1) {
        // Turn LED on
        gpio_set_level(BLINK_GPIO, 1);
        vTaskDelay(500 / portTICK_PERIOD_MS);

        // Turn LED off
        gpio_set_level(BLINK_GPIO, 0);
        vTaskDelay(500 / portTICK_PERIOD_MS);
    }
}

void app_main(void)
{
    printf("Blink task starting...\n");
    xTaskCreate(blink_task, "blink_task", 1024, NULL, 5, NULL);
}
