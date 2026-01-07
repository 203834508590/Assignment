#include <stdio.h>
#include "meter_data.h"

extern SerializeResult serialize_to_json(const GatewayData *input, char *buf, size_t buf_size);

int main() {
    DataPoint dp = {"1970-01-01 00:00", "1970-01-01 00:00", 107.752, "OK"};
    DeviceReading dev = {"water", "waterstarm", "stromleser_50898527", "m3", &dp, 1};
    GatewayData gw = {"gateway_1234", "1970-01-01", "stromleser", 15, 1, &dev, 1};

    char buffer[2048]; // Max size documented in README [cite: 93]
    if (serialize_to_json(&gw, buffer, sizeof(buffer)) == SERIALIZE_OK) {
        printf("%s\n", buffer);
    }
    return 0;
}