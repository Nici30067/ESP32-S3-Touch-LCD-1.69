#include "wifi.h"
//#include "pin_config.h"
#include <Arduino.h>
#include "WiFi.h"  //wireless lan WLAN capabilities
#include "power.h"
#include "ui.h"
#include "timer.h"


const int WIFI_TIMEOUT = 0;
bool timerIsOver = false;

void wifiTimerCb(lv_timer_t *timer) {
  timerIsOver = true;
}

static void connectToWifiAndGetCurrentTime(void *user_data) {
  lv_timer_t *timeOutTimer = lv_timer_create(wifiTimerCb, WIFI_TIMEOUT, &user_data);
  lv_timer_ready(timeOutTimer);
  WiFi.mode(WIFI_STA);
  WiFi.begin("D", "11111112");
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  USBSerial.print("Connecting to WiFi ..");
  lv_label_set_text(get_wifi_time_button_label, "start");

  while (WiFi.status() != WL_CONNECTED && !timerIsOver) {
  }

  if (WiFi.status() == WL_CONNECTED) {
    lv_label_set_text(get_wifi_time_button_label, "connected");
    USBSerial.println(WiFi.localIP());
    updateAndRefreshToCorrectTime();
    turnOffWifi();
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
  //USBSerial.println("time server started");
  time(&t);  // Get current time information, followUp
  //USBSerial.print("t=");
  //USBSerial.println(t);
  //wifi_server_timeout++;
  //if (wifi_server_timeout > 60) {
  //  lv_label_set_text(get_wifi_time_button_label, "Prob server");  //server antwortet nicht
 // }
  if (t > 1577836800) {  //time fetch ist sinnvoll
    struct tm *timeinfo = localtime(&t);
    //USBSerial.println(timeinfo->tm_hour);
    //USBSerial.println(timeinfo->tm_min);
    //USBSerial.println("time fetch successfull");
    lv_label_set_text(get_wifi_time_button_label, "time");

    year = timeinfo->tm_year + 1900;
    month = timeinfo->tm_mon + 1;
    day = timeinfo->tm_mday;
    hour = timeinfo->tm_hour;
    minute = timeinfo->tm_min;
    second = timeinfo->tm_sec;
    //USBSerial.println("current time store successfull");
    rtc.setDateTime(year, month, day, hour, minute, second);
    //USBSerial.println("rtc set date successfull");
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
  lv_event_code_t code = lv_event_get_code(e);
  lv_async_call(connectToWifiAndGetCurrentTime, NULL);
}
