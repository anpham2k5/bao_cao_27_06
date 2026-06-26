#include "ADCTouchSensor.h"


ADCTouchSensor pressure1(PA1, PA5, 150);
ADCTouchSensor pressure2(PA2, PA6, 150);
ADCTouchSensor pressure3(PA3, PA7, 150);
ADCTouchSensor pressure4(PA4, PA8, 150);
void setup() {
  Serial.begin(115200);           
  delay(2000);

  analogReadResolution(12);       
  pressure1.begin(4000); 
  pressure2.begin(4000); 
  pressure3.begin(4000); 
  pressure4.begin(4000); 
  
}
void inThangCot(float v1, float v2, float v3, float v4) {
  char s1[12], s2[12], s3[12], s4[12];
  char buffer[60];

  dtostrf(v1, 8, 2, s1);
  dtostrf(v2, 8, 2, s2);
  dtostrf(v3, 8, 2, s3);
  dtostrf(v4, 8, 2, s4);

  
  snprintf(buffer, sizeof(buffer), "%s    %s    %s    %s", s1, s2, s3, s4);
  
  // In kết quả cuối cùng ra Hercules
  Serial.println(buffer); 
}
void loop() {
  unsigned int startTime = micros();
  float value1 = pressure1.read(100); 
  float value2 = pressure2.read(100);
  float value3 = pressure3.read(100);
  float value4 = pressure4.read(100);
  unsigned int endTime = micros();
  unsigned int Time = endTime - startTime;
  Serial.print("Thoi gian do: ");
  Serial.println(Time);
inThangCot(value1, value2, value3, value4);
delay(2000);
}