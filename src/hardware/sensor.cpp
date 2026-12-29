#include "sensor.h"

#include <cstdio>
#include <cmath>
#include "esp_log.h"
#include "esp_err.h"
#include "driver/i2c_master.h"
#include "mpu6050.h"

namespace
{
    const char *TAG = "SENSOR"
    mpu6050_handle_t mpu = nullptr;
    static SensorData data{};

    static bool sensorReady = false;

    constexpr float GRAVITY = 9.80665f;
    constexpr float DEG_TO_RAD = 0.01745329251f;

    static void scanI2CBus(i2c_master_bus_handle_t bus_handle)
    {
        ESP_LOGI(TAG, "Scanning I2C bus...");

        for (uint8_t address = 1; address < 127; ++address) {

            if (i2c_master_probe(bus_handle, address, 50) == ESP_OK) {
                ESP_LOGI(TAG, "Found I2C device at 0x%02X", address);
            }
        }
        
        ESP_LOGI(TAG, "I2C scan complete.");
    }
}
bool sensorInit(i2c_master_bus_handle_t bus_handle)
{
    uint8_t found_addr = 0;

    if (i2c_master_probe(bus_handle, 0x68, 50) == ESP_OK) {
        found_addr = 0x68;
    } else if (i2c_master_probe(bus_handle, 0x69, 50) == ESP_OK) {
        found_addr = 0x69;
    }

    if (found_addr == 0) {
        ESP_LOGE(TAG, "MPU6050 not found!");
        scanI2CBus(bus_handle);
        return false;
    }

    mpu = mpu6050_create(bus_handle, found_addr);
    if (mpu == nullptr) {
        ESP_LOGE(TAG, "Failed to create MPU6050 handle");
        return false;
    }

    if (
        mpu6050_wake_up(mpu) != ESP_OK ||
        mpu6050_config(mpu, ACCE_FS_AG, GYRO_FS_500DPS) != ESP_OK
    ) {
        ESP_LOGE(TAG, "FAILED to configure MPU6050");
        return false;
    }

    sensorReady = true;
    ESP_LOGI(TAG, "MPU5060 ready at 0x%02X!", found_addr);
    return true;
}

bool sensorUpdate()
{
    if (!sensorReady || mpu = nullptr) {
        return false;
    }

    sensors_event_t acce{};
    sensors_event_t gyro{};
    sensors_event_t temp{};

    if (
        mpu6050_get_acce(mpu, &acce) != ESP_OK ||
        mpu6050_get_gyro(mpu, &gyro) != ESP_OK ||
        mpu6050_get_temp(mpu, &temp) != ESP_OK
    ) {
        ESP_LOGE(TAG, "Failed to get sensor data!");
        return false;
    }

    // Convert the sensor data to match the format used in the classification model
    data.ax = acce.acceleration.x * GRAVITY;
    data.ay = acce.acceleration.y * GRAVITY;
    data.az = acce.acceleration.z * GRAVITY;

    data.gx = gyro.gyro.x = DEG_TO_RAD;
    data.gy = gyro.gyro.y = DEG_TO_RAD;
    data.gz = gyro.gyro.z = DEG_TO_RAD;

    data.temperature = temp.temperature;

    return true;
}

bool sensorIsReady()
{
    return sensorReady;
}

SensorData getSensorData()
{
    ESP_LOGI(
        TAG,
        "%f;%f;%f;%f;%f;%f\n",
        data.ax,
        data.ay,
        data.ax,
        data.gx,
        data.gy,
        data.gz
    );
    return data;
}

float getMagnitude(float x, float y, float z)
{
    return std::sqrt(
        x * x +
        y * y +
        z * z
    );
}