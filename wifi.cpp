#include "wifi.h"
//#include "pin_config.h"
#include <Arduino.h>
#include "WiFi.h"  //wireless lan WLAN capabilities
#include "power.h"
#include "ui.h"
#include "timer.h"


const int WIFI_TIMEOUT = 1000;
const int SEVER_TIMEOUT = 30000;
lv_timer_t *timeOutTimer;

void receiveActualTime(lv_timer_t *timer) {
  time(&t);  // Get current time information, followUp
  //USBSerial.print("t=");
  //USBSerial.println(t);
  //wifi_server_timeout++;
  //if (wifi_server_timeout > 60) {
  //  lv_label_set_text(get_wifi_time_button_label, "Prob server");  //server antwortet nicht
  // }

  if (t > 1577836800) {  //time fetch ist sinnvoll
    USBSerial.println("time fetch ist acutally useful");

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
    USBSerial.println("minute ist " + minute);
    rtc.setDateTime(year, month, day, hour, minute, second);
    //USBSerial.println("rtc set date successfull");
  }
}
//WiFi.disconnect();      USBSerial.println("disconnect for startup second wifi");
//USBSerial.println(wifi_state);
//WiFi.mode(WIFI_MODE_NULL);    // Vollständiges Reset
void startTimeServerFetch() {
  configTime(1 * 3600, 1 * 3600, "pool.ntp.org", "1.pool.ntp.org");  // Time zone
  USBSerial.println("time server started");
  lv_timer_t *serverTimeoutTimer = lv_timer_create(receiveActualTime, SEVER_TIMEOUT, NULL);
  //lv_timer_ready(serverTimeoutTimer);
}
void wifiCbGetTimeOrTurnoff(lv_timer_t *timer) {
  if (WiFi.status() == WL_CONNECTED) {
    lv_label_set_text(get_wifi_time_button_label, "connected");
    USBSerial.println(WiFi.localIP());
    startTimeServerFetch();
    lv_timer_del(timeOutTimer);
  } 
  /*else {
    lv_label_set_text(get_wifi_time_button_label, "error");
    turnOffWifi();
  }*/
}
static void startWifiConnection(void *user_data) {
  WiFi.mode(WIFI_STA);
  WiFi.begin("D", "11111112");
  WiFi.setTxPower(WIFI_POWER_8_5dBm);
  USBSerial.print("Connecting to WiFi ..");
  lv_label_set_text(get_wifi_time_button_label, "start");
  timeOutTimer = lv_timer_create(wifiCbGetTimeOrTurnoff, WIFI_TIMEOUT, NULL);
  lv_timer_set_repeat_count(timeOutTimer, 15);
  //lv_timer_ready(timeOutTimer);

}



void turnOffWifi() {
  WiFi.disconnect(true, true);
  USBSerial.println("wifi disconnected");  //wlan energiesparmodus
  delay(10);
  WiFi.mode(WIFI_OFF);  //btStop();
  USBSerial.println("Wifi disabled for better battery duration");
}

void event_handler_get_wifi_time_button(lv_event_t *e) {
  lv_event_code_t code = lv_event_get_code(e);
  lv_async_call(startWifiConnection, NULL);
}