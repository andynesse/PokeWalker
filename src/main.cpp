#include <cstdint>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_log.h"
#include "esp_err.h"
#include "esp_timer.h"

#include "driver/i2c_master.h"

#include "app/application.h"
#include "hardware/display.h"
#include "hardware/sensor.h"

static const char *TAG = "MAIN";

namespace
{
    const char *TAG = "MAIN";
    Application application;
    i2c_master_bus_handle_t i2c_bus_handle = nullptr;
}



static void i2cBusInit()
{
    i2c_master_bus_config_t bus_config = {};
    bus_config.i2c_port = I2C_NUM_0;

    // Serial Data set to GPIO 8
    bus_config.sda_io_num = GPIO_NUM_8;
    // Serial Clock set to GPIO 9
    bus_config.scl_io_num = GPIO_NUM_9;

    bus_config.clk_source = I2C_CLK_SRC_DEFAULT;
    bus_config.glitch_ignore_cnt = 7;
    bus_config.flags.enable_internal_pullup = true;

    ESP_ERROR_CHECK(i2c_new_master_bus(&bus_config, &i2c_bus_handle));
}

extern "C" void app_main(void)
{
    ESP_LOGI(TAG, "Booting...")

    i2cBusInit();

    // Start the display and IMU on the i2c bus
    displayInit(i2c_bus_handle);
    sensorInit(i2c_bus_handle);

    application.init();

    // Main loop
    while (True)
    {
        uint64_t now = esp_timer_get_time();

        application.update(now);

        // Loop iter
        vTaskDelay(pdMS_TO_TICKS(1));
    }
    
}