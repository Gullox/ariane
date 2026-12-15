#pragma once

class WifiService
{
private:
    const char *ssid;
    const char *password;
    unsigned long lastAttemptMs;
    unsigned long reconnectIntervalMs;

public:
    WifiService(const char *ssid, const char *password, unsigned long reconnectIntervalMs);

    void begin();
    void update();
};
