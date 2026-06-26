#include "ADCTouchSensor.h"

// Khởi tạo cảm biến: chân PA0 là cảm biến, PA1 là chân xả, delay 50us
ADCTouchSensor pressure1(PA3, PA0, 150);
// ADCTouchSensor pressure2(PA4, PA1, 150);
void setup() {
  Serial.begin(115200);           // Bắt đầu giao tiếp Serial
  delay(2000);

  analogReadResolution(12);       // Độ phân giải ADC 12 bit
  pressure1.begin(4000); 
  // pressure2.begin(4000);          // Lấy baseline khi KHÔNG NHẤN
}

void loop() {
  unsigned long startTime = micros();
  float value1 = pressure1.read(100); // Đọc giá trị áp lực (đã trừ baseline)
  // float value2 = pressure2.read(100);
  unsigned long endTime = micros();
  unsigned long executionTime = endTime - startTime;

Serial.print("Gia tri ADC: ");
Serial.println(value1 + value2);
// Serial.println(value1);
// Serial.println(value2);

Serial.print("Thoi gian do: ");
Serial.print(executionTime);
Serial.println(" us");
delay(2000);
}