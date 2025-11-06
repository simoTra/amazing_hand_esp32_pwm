#ifndef SECRETS_H
#define SECRETS_H

#include <Arduino.h>

class Secrets
{
public:
    static constexpr const char *WIFI_AP_SSID = "ssid-here";
    static constexpr const char *WIFI_AP_PASSWORD = "super-secret-password"; // min 8 chars
};
#endif
