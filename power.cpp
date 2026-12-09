#include "power.h"
#include "timer.h"
#include "wifi.h"
#include "pin_config.h"
#include <Arduino.h>

HWCDC USBSerial;
int inputPin = 40;   // Define GPIO40 as input
int outputPin = 41;  // Define GPIO41 as output
bool buttonState = false;
int backlight_pwm = 0;
int last_touch_time = 0;    //zeit in ms für 60s timeout von Screen
int voltageDividerPin = 1;  // GPIO1 pin
float vRef = 3.3;           // Power supply voltage of ESP32-S3 (unit: volts)
float R1 = 200000.0;        // Resistance value of the first resistor (unit: ohms)
float R2 = 100000.0;
lv_obj_t *bar;
lv_obj_t *bar_volt;
lv_obj_t *label_voltage;
String voltageStr;
int every_ten_sec_counter = -2;
int SCREEN_TIMEOUT = 60000;


void setEspToSleep() {

      analogWrite(LCD_BL, 0);
      pinMode(LCD_BL, OUTPUT);
      digitalWrite(LCD_BL, HIGH);
      //esp_sleep_enable_timer_wakeup(10 * 1000000ULL);
      esp_sleep_enable_ext0_wakeup(GPIO_NUM_14, LOW);
      lv_obj_set_tile(tv, tile1, LV_ANIM_OFF);
      digitalWrite(LCD_BL, LOW);
      //delay(500);           this causes a panic
      esp_light_sleep_start();
      digitalWrite(LCD_BL, HIGH);  //display aktiv nachdem light sleep beendet
      if (backlight_pwm != 0) {
        analogWrite(LCD_BL, backlight_pwm);
      }
      every_ten_sec_counter = 10;
      last_touch_time = millis();  //60 sec timer wird auch jetzt neu gestartet
    //delay(100);  // Used to eliminate button noise
}
//esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_PERIPH, ESP_PD_OPTION_OFF);
//esp_sleep_pd_config(ESP_PD_DOMAIN_SLOW_MEM, ESP_PD_OPTION_OFF);
//esp_sleep_pd_config(ESP_PD_DOMAIN_RTC_FAST_MEM, ESP_PD_OPTION_OFF);
//esp_sleep_enable_timer_wakeup(20000000)
//esp_deep_sleep_start();
void check_lcd_bl_timeout_timer() {
  if(lv_disp_get_inactive_time(NULL) > SCREEN_TIMEOUT && !timer_is_activated && /*IF WIFI IS NOT DONE && */lv_anim_count_running()<1){
    setEspToSleep();
  }
  //yield();delay(50);      // kein plan wozu ich das hier mal benutzt habe
}
