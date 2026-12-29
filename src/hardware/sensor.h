#ifndef SENSOR_H
#define SENSOR_H

#include "driver/i2c_master.h"

struct SensorData {
    float ax;
    float ay;
    float az;

    float gx;
    float gy;
    float gz;

    float temperature;
};

bool sensorInit(i2c_master_bus_handle_t bus_handle);
bool sensorUpdate();
bool sensorIsReady();

SensorData getSensorData();

float getMagnitude(float x, float y, float z);

#endif