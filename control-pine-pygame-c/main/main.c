#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "driver/touch_pad.h"
#include "esp_err.h"
#include "esp_log.h"

#define TOUCH_THRESHOLD_PERCENT 80

// Pines táctiles asignados a direcciones
#define TOUCH_UP TOUCH_PAD_NUM4    // GPIO13
#define TOUCH_DOWN TOUCH_PAD_NUM5  // GPIO12
#define TOUCH_LEFT TOUCH_PAD_NUM6  // GPIO14
#define TOUCH_RIGHT TOUCH_PAD_NUM7 // GPIO27

static const char *TAG = "TouchControl";

// Estructura para guardar la info de cada touch pad
typedef struct
{
    touch_pad_t pad_num;
    const char *name;
    uint16_t base_value;
    uint16_t threshold;
    bool last_state;
} touch_button_t;

// Creamos 4 botones táctiles
static touch_button_t buttons[] = {
    {TOUCH_UP, "ARRIBA", 0, 0, false},
    {TOUCH_DOWN, "ABAJO", 0, 0, false},
    {TOUCH_LEFT, "IZQUIERDA", 0, 0, false},
    {TOUCH_RIGHT, "DERECHA", 0, 0, false}};

// Función que lee y determina si un botón está tocado
static bool is_touched(touch_button_t *btn)
{
    uint16_t value;
    touch_pad_read_filtered(btn->pad_num, &value);
    return (value < btn->threshold);
}

void app_main(void)
{
    ESP_LOGI(TAG, "Inicializando touch pads...");
    ESP_ERROR_CHECK(touch_pad_init());

    // Configurar cada pad
    for (int i = 0; i < 4; i++)
    {
        ESP_ERROR_CHECK(touch_pad_config(buttons[i].pad_num, 0));
    }

    // Iniciar filtro
    touch_pad_filter_start(10);

    // Calibración de cada touch pad
    ESP_LOGI(TAG, "Calibrando touch pads...");
    for (int i = 0; i < 4; i++)
    {
        uint32_t sum = 0;
        uint16_t value;
        for (int j = 0; j < 10; j++)
        {
            touch_pad_read_filtered(buttons[i].pad_num, &value);
            sum += value;
            vTaskDelay(pdMS_TO_TICKS(50));
        }
        buttons[i].base_value = sum / 10;
        buttons[i].threshold = (buttons[i].base_value * TOUCH_THRESHOLD_PERCENT) / 100;
        ESP_LOGI(TAG, "%s: base=%d umbral=%d",
                 buttons[i].name, buttons[i].base_value, buttons[i].threshold);
    }

    ESP_LOGI(TAG, "Listo. Esperando toques...");

    while (1)
    {
        for (int i = 0; i < 4; i++)
        {
            bool touched = is_touched(&buttons[i]);

            // Detectar flanco descendente (inicio de toque)
            if (touched && !buttons[i].last_state)
            {
                printf("%s\n", buttons[i].name); // Enviar por Serial
            }

            buttons[i].last_state = touched;
        }

        vTaskDelay(pdMS_TO_TICKS(20));
    }
}
