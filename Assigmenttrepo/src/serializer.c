#include "meter_data.h"
#include <stdio.h>

SerializeResult serialize_to_json(const GatewayData *input, char *buf, size_t buf_size) {
    if (!input || !buf || buf_size == 0) return SERIALIZE_ERROR_INVALID_INPUT;

    // Start JSON array and gateway object [cite: 53, 86]
    int written = snprintf(buf, buf_size,
        "[\n  {\n"
        "    \"gatewayId\": \"%s\",\n"
        "    \"date\": \"%s\",\n"
        "    \"deviceType\": \"%s\",\n"
        "    \"interval minutes\": %d,\n"  // Space used per mandatory format [cite: 58]
        "    \"total_readings\": %d,\n"
        "    \"values\": {\n"
        "      \"device_count\": %d,\n"
        "      \"readings\": [\n",
        input->gatewayId, input->date, input->deviceType, 
        input->interval_minutes, input->total_readings, input->device_count);

    if (written < 0 || (size_t)written >= buf_size) return SERIALIZE_ERROR_BUFFER_TOO_SMALL;

    for (int i = 0; i < input->device_count; i++) {
        DeviceReading *dev = &input->readings[i];
        int dev_written = snprintf(buf + written, buf_size - written,
            "        {\n"
            "          \"media\": \"%s\",\n"
            "          \"meter\": \"%s\",\n"
            "          \"deviceId\": \"%s\",\n"
            "          \"unit\": \"%s\",\n"
            "          \"data\": [\n",
            dev->media, dev->meter, dev->deviceId, dev->unit);
        
        written += dev_written;
        if (written >= buf_size) return SERIALIZE_ERROR_BUFFER_TOO_SMALL;

        for (int j = 0; j < dev->data_count; j++) {
            DataPoint *dp = &dev->data_points[j];
            // Format "total [unit]" name dynamically [cite: 72]
            char unit_field[32];
            snprintf(unit_field, sizeof(unit_field), "total %s", dev->unit);

            int dp_written = snprintf(buf + written, buf_size - written,
                "            {\n"
                "              \"timestamp\": \"%s\",\n"
                "              \"meter datetime\": \"%s\",\n"
                "              \"%s\": %.3f,\n" // Numbers not as strings [cite: 84]
                "              \"status\": \"%s\"\n"
                "            }%s",
                dp->timestamp, dp->meter_datetime, unit_field, dp->total_value, dp->status,
                (j < dev->data_count - 1) ? ",\n" : "\n");
            
            written += dp_written;
            if (written >= buf_size) return SERIALIZE_ERROR_BUFFER_TOO_SMALL;
        }
        written += snprintf(buf + written, buf_size - written, 
                           "          ]\n        }%s", (i < input->device_count - 1) ? ",\n" : "\n");
    }

    // Close JSON structure [cite: 78, 79]
    written += snprintf(buf + written, buf_size - written, "      ]\n    }\n  }\n]");

    if (written >= buf_size) return SERIALIZE_ERROR_BUFFER_TOO_SMALL;
    return SERIALIZE_OK;
}