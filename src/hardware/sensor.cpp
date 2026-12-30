#include "sensor.h"

#include <cstdio>
#include <cmath>
#include "esp_log.h"
#include "esp_err.h"
#include "driver/i2c_master.h"
//#include "mpu6050.h"

namespace
{
    const char *TAG = "SENSOR";
    i2c_master_dev_handle_t mpu_dev = nullptr;
    SensorData data{};

    bool sensorReady = false;

    constexpr uint8_t REG_GYRO_CONFIG  = 0x1B;
    constexpr uint8_t REG_ACCEL_CONFIG = 0x1C;
    constexpr uint8_t REG_ACCEL_XOUT_H = 0x3B;
    constexpr uint8_t REG_PWR_MGMT_1   = 0x6B;
    constexpr float ACCEL_SCALE_4G     = 8192.0f;
    constexpr float GYRO_SCALE_500     = 65.5f;

    constexpr float GRAVITY = 9.80665f;
    constexpr float DEG_TO_RAD = 0.01745329251f;

    esp_err_t writeRegister(uint8_t reg, uint8_t value) {
        uint8_t buf[2] = {reg, value};
        return i2c_master_transmit(mpu_dev, buf, sizeof(buf), 100);
    }

    void scanI2CBus(i2c_master_bus_handle_t bus_handle)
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

    i2c_device_config_t dev_cfg = {};
    dev_cfg.dev_addr_length = I2C_ADDR_BIT_LEN_7;
    dev_cfg.device_address = found_addr;
    dev_cfg.scl_speed_hz = 400000;

    if (i2c_master_bus_add_device(bus_handle, &dev_cfg, &mpu_dev) != ESP_OK) {
        ESP_LOGE(TAG, "Failed to add MPU6050 device");
        return false;
    }

    if (
        writeRegister(REG_PWR_MGMT_1, 0x00) != ESP_OK ||
        writeRegister(REG_GYRO_CONFIG, 0x08) != ESP_OK ||
        writeRegister(REG_ACCEL_CONFIG, 0x08) != ESP_OK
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
    if (!sensorReady || mpu_dev == nullptr) {
        return false;
    }

    uint8_t reg = REG_ACCEL_XOUT_H;
    uint8_t raw[14] = {};
    if (i2c_master_transmit_receive(mpu_dev, &reg, 1, raw, sizeof(raw), 100) != ESP_OK) {
        return false;
    }

    int16_t raw_ax   = (raw[0]  << 8) | raw[1];
    int16_t raw_ay   = (raw[2]  << 8) | raw[3];
    int16_t raw_az   = (raw[4]  << 8) | raw[5];
    int16_t raw_temp = (raw[6]  << 8) | raw[7];
    int16_t raw_gx   = (raw[8]  << 8) | raw[9];
    int16_t raw_gy   = (raw[10] << 8) | raw[11];
    int16_t raw_gz   = (raw[12] << 8) | raw[13];

    // Convert the sensor data to match the classification model
    data.ax = (raw_ax / ACCEL_SCALE_4G) * GRAVITY;
    data.ay = (raw_ay / ACCEL_SCALE_4G) * GRAVITY;
    data.az = (raw_az / ACCEL_SCALE_4G) * GRAVITY;

    data.gx = (raw_gx / GYRO_SCALE_500) * DEG_TO_RAD;
    data.gy = (raw_gy / GYRO_SCALE_500) * DEG_TO_RAD;
    data.gz = (raw_gz / GYRO_SCALE_500) * DEG_TO_RAD;

    data.temperature = (raw_temp / 340.0f) + 36.53f;

    return true;
}

bool sensorIsReady()
{
    return sensorReady;
}

SensorData getSensorData()
{
//    ESP_LOGI(
//         TAG,
//         "%f;%f;%f;%f;%f;%f\n",
//         data.ax,
//         data.ay,
//         data.ax,
//         data.gx,
//         data.gy,
//         data.gz
//     );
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