#ifndef METER_DATA_H
#define METER_DATA_H

#include <stdint.h>
#include <stddef.h>

// Represents an individual data point [cite: 45]
typedef struct {
    char timestamp[20];       // YYYY-MM-DD HH:MM [cite: 46]
    char meter_datetime[20];  // YYYY-MM-DD HH:MM [cite: 47]
    double total_value;       // Total meter value [cite: 48]
    char status[8];           // Status [cite: 49]
} DataPoint;

// Represents a device and its readings [cite: 38, 39]
typedef struct {
    char media[16];           // Media type [cite: 41]
    char meter[20];           // Meter type [cite: 42]
    char deviceId[32];        // Device ID [cite: 43]
    char unit[8];             // Unit [cite: 44]
    DataPoint *data_points;   // Array of points [cite: 45]
    uint16_t data_count;
} DeviceReading;

// Top-level Gateway structure [cite: 30]
typedef struct {
    char gatewayId[32];       // gateway Id [cite: 31]
    char date[12];            // date (YYYY-MM-DD) [cite: 32]
    char deviceType[20];      // deviceType [cite: 33]
    int interval_minutes;     // interval_minutes [cite: 34]
    int total_readings;       // total_readings [cite: 35]
    DeviceReading *readings;  // List of device readings [cite: 38]
    uint16_t device_count;    // Number of devices [cite: 37]
} GatewayData;

typedef enum {
    SERIALIZE_OK = 0,
    SERIALIZE_ERROR_BUFFER_TOO_SMALL,
    SERIALIZE_ERROR_INVALID_INPUT
} SerializeResult;

#endif