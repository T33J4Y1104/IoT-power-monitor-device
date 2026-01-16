#include <stdio.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/semphr.h"
#include "freertos/queue.h"

#include "esp_wifi.h"
#include "esp_system.h"
#include "nvs_flash.h"
#include "esp_event.h"
#include "esp_netif.h"
#include "protocol_examples_common.h"

//ADC library
#include "esp_adc/adc_oneshot.h"


#define ADC_PIN ADC_CHANNEL_0 // VP pin
#define ADC_UNIT ADC_UNIT_1
#define ADC_BANDWIDTH ADC_BITWIDTH_12 // 12 bit ADC resolution = 4096
#define ADC_ATTEN ADC_ATTEN_DB_12 // 0-3.6V range



void app_main(void)
{
    int adc_value;
    adc_oneshot_unit_handle_t adc_handle;

    // Configure ADC
    adc_oneshot_unit_init_cfg_t init_config = {
        .unit_id = ADC_UNIT,
      .clk_src = ADC_RTC_CLK_SRC_DEFAULT,
    };

    ESP_ERROR_CHECK(adc_oneshot_new_unit(&init_config, &adc_handle));

    adc_oneshot_chan_cfg_t config = {
        .bitwidth = ADC_BANDWIDTH,
        .atten = ADC_ATTEN,
    };

    ESP_ERROR_CHECK(adc_oneshot_config_channel(adc_handle, ADC_PIN, &config));

    while(1) {
        // Read ADC value
       ESP_ERROR_CHECK(adc_oneshot_read(adc_handle, ADC_PIN, &adc_value));
        printf("ADC Value: %d\n", adc_value);

        vTaskDelay(1000 / portTICK_PERIOD_MS); // Delay for 1 second
    }
}
