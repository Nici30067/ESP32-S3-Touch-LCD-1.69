#ifndef WIFI_H
#define WIFI_H

extern bool timerIsOver;
extern const int WIFI_TIMEOUT;


void updateAndRefreshToCorrectTime();
void turnOffWifi();
void connectToWifiAndGetCurrentTime();

#endif