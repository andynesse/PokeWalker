#pragma once

#include "../events/event_bus.h"
#include "../../hardware/sensor.h"

#include <cstdint>

class StepDetector
{
public:
    explicit StepDetector(EventBus &eventBus);

    void init(uint64_t now);
    void update(const SensorData &data, uint64_t now);

private:
    EventBus &eventBus;
    uint64_t startTime = 0;
    uint64_t lastStepTime = 0;
    uint64_t peakStartTime = 0;
    uint64_t quietStartTime = 0;
    float gravityMagnitude = 9.81f;
    float filteredMotion = 0.0f;
    float peakValue = 0.0f;
    bool gravityCalibrated = false;
    bool inPeak = false;
};
