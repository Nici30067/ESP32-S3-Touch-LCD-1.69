#include "wifi.h"
//#include "pin_config.h"
#include <Arduino.h>
#include "WiFi.h"  //wireless lan WLAN capabilities
#include "power.h"
#include "ui.h"
#include "timer.h"


const int WIFI_TIMEOUT = 15000;
const int SEVER_TIMEOUT = 30000;
bool timerIsOver = false;
bool serverTimerIsOver = false;

void wifiTimerCb(lv_timer_t *timer) {
  timerIsOver = true;
}
void serverTimeoutTimerCb(lv_timer_t *timer) {
  serverTimerIsOver = true;
}

void connectToWifiAndGetCurrentTime(void *user_data) {
  lv_timer_t *timeOutTimer = lv_timer_create(wifiTimerCb, WIFI_TIMEOUT, NULL);
  lv_timer_ready(timeOutTimer);
  vTaskDelay(pdMS_TO_TICKS(500));  // this is supposed to be non blocking
  WiFi.mode(WIFI_STA);
  WiFi.begin("D", "11111112");
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  USBSerial.print("Connecting to WiFi ..");

  while (WiFi.status() != WL_CONNECTED && !timerIsOver) {
  }

  if (WiFi.status() == WL_CONNECTED) {
    lv_label_set_text(get_wifi_time_button_label, "connected");
    USBSerial.println(WiFi.localIP());
    vTaskDelay(pdMS_TO_TICKS(500));
    USBSerial.println("Method call to updateAndRefreshToCorrectTime");
    updateAndRefreshToCorrectTime();
    USBSerial.println("Method updateAndRefreshToCorrectTime is now done with work");


    //turnOffWifi();
    //USBSerial.println("Wifi is now OFF");

  } else {
    lv_label_set_text(get_wifi_time_button_label, "error");
    turnOffWifi();
  }
}
//WiFi.disconnect();      USBSerial.println("disconnect for startup second wifi");
//USBSerial.println(wifi_state);
//WiFi.mode(WIFI_MODE_NULL);    // Vollständiges Reset
void updateAndRefreshToCorrectTime() {
  configTime(1 * 3600, 1 * 3600, "pool.ntp.org", "1.pool.ntp.org");  // Time zone
  unsigned long currentTime = millis();
  vTaskDelay(pdMS_TO_TICKS(500));
  USBSerial.println("time server started");
  time(&t);  // Get current time information, followUp
  unsigned long currenttTime = millis();
  USBSerial.print("t=");
  //USBSerial.println(t);
  //lv_timer_t *serverTimeoutTimer = lv_timer_create(serverTimeoutTimerCb, SEVER_TIMEOUT, NULL);
  //lv_timer_ready(serverTimeoutTimer);

  while (t < 1577836800) {
    delay(1000);
    USBSerial.println("Still waiting for time server");
  }
  if (t > 1577836800) {  //time fetch ist sinnvoll
    USBSerial.println("time fetch ist acutally useful");
    struct tm *timeinfo = localtime(&t);
    lv_label_set_text(get_wifi_time_button_label, "time");

    year = timeinfo->tm_year + 1900;
    month = timeinfo->tm_mon + 1;
    day = timeinfo->tm_mday;
    hour = timeinfo->tm_hour;
    minute = timeinfo->tm_min;
    second = timeinfo->tm_sec;
    USBSerial.println("current time store successfull");
    USBSerial.println("minute ist " + minute);
    rtc.setDateTime(year, month, day, hour, minute, second);
    USBSerial.println("rtc set date successfull");
  }
}

void turnOffWifi() {
  WiFi.disconnect(true, true);
  USBSerial.println("wifi disconnected");  //wlan energiesparmodus
  delay(50);
  WiFi.mode(WIFI_OFF);  //btStop();
  USBSerial.println("Wifi disabled for better battery duration");
}

void event_handler_get_wifi_time_button(lv_event_t *e) {
  lv_label_set_text(get_wifi_time_button_label, "start");
  lv_event_code_t code = lv_event_get_code(e);
  lv_async_call(connectToWifiAndGetCurrentTime, NULL);
  //connectToWifiAndGetCurrentTime();
}
