this is a advanced esp 32 s3 1.69 inch touch lcd project

TODO:
                  aktivieren und deaktivieren des displays mit arm turn
                  cpu needs to work up everything. this resolves in error as display timer since last touch is not updated correctly
                  simplify wifi method with async calls
                  add if(!Serial) to turnOff 
		check the demo files for faster and better temperatur chart api	
		
                  Ziel: Smartwacht bauen!
                  TILE ANIMATION CALLBACK
                -refresh für qmi rein in callback
      energiestatistik Chart: alle striche entfernen und Zahlen weiter rechts
      -irgendwas mit dem buzzer
      -alles raus aus loop und rein in callbacks(als event bsp tile focused)
      -LIGHT SLEEP FORCED WAKE UP DAMIT ER NICHT UNTER THRESHOLD 3.5V LÄUFT 
-moisture tolerance : https://files.waveshare.com/wiki/common/Esp32-s3_technical_reference_manual_en.pdf; s. 1418
-Wetter anzeigen
-puls messen (mit zusatzsensor)
-display soll langsam aus gehen und nicht abrubt dunkel
-Benachrichtigung vom handy
-deepdive uhr: https://www.reddit.com/r/3Dprinting/comments/mkz25o/my_friend_and_i_3d_printed_the_housing_for_a_diy/
-rgb strip steuern via matter: https://docs.espressif.com/projects/arduino-esp32/en/latest/matter/matter.html
-Idee für wrist induced backlight activation:
      -bei gyrometer innerhalb bereich x, licht an. Jedoch nur, wenn acc so ist
          -viele tests machen
      -wenn gyroskop innerhalb xxx ist, an das lciht(immer in position mit display nach obne)

      -wenn alle beträge der acc data addiert weniger als 0.4 sind, display an

EFFICIENCY
Youtube video: https://www.youtube.com/watch?v=K42VbYoDgjU
-1 HZ wenn kein touch auf displayd
-LVGL WEBSITE-> SLEEP MANAGEMENT
setCpuFrequencyMhz(20);
sys_delay_ms(1000);

