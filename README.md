# Báo cáo tiến độ nghiên cứu ngày 23/05/2026
## A. Công việc đã làm
- Thí nghiệm tiến hành đo giá trị với 2 tụ song song bằng 2 phương pháp ADCTouchSensor và RC+Timer
- Nghiên cứu cảm biến dùng 4 tụ
## B. Khó Khăn
## C. Báo cáo chi tiết
### 1. Cấu tạo phần cứng
- 2 miếng PCB 1 mặt làm bản cực GND với kích thước 27.5x31.5(mm).
- 1 miếng PCB 2 mặt làm bản cực đo với kích thước 21x23.5(mm).  
- Hàn dây vào 4 mặt đông
- Giữa 2 bản tụ là một lớp xốp điện môi với chiều dày 6mm. 
- Đặt 2 miếng PCB 1 mặt ở ngoài, miếng PCB 2 mặt ở giữa, giữa các mặt đồng có lớp xốp đàn hồi tạo thành cảm biến điện dung cấu tạo giống 2 tụ mắc song song     
### 2. Sơ đồ nguyên lí
#### a. ADCTouchSensor
<div align="center">

![](image/sodoADC.jpg)

</div> 

#### b. RC+Timer
<div align="center">

![](image/sodoRCtimer.jpg)

</div> 
Giá trị điện trở: 3.3M

#### 3.Khối lượng đo
 <div align="center">

![](image/300.jpg)

</div> 
<div align="center">

![](image/600.jpg)

</div> 
<div align="center">

![](image/900.jpg)

</div> 
<div align="center">

![](image/1200.jpg)

</div> 
<div align="center">

![](image/1500.jpg)

</div> 
Khối lượng trong quá trình đo sai số ±20g

### 4. Tiến hành đo
#### a. RC+Timer
##### Thời gian đo

```
Thời gian đo khoảng 400ms cho 100 mẫu
```

##### Đồ thị kết quả với khối lượng khác nhau
<div align="center">

![](image/do_thi_RC+timer.png)

</div>

#### b. ADCTouchSensor
##### Khi dùng int
###### Thời gian đo
```
Thời gian đo 60135 us cho 100 mẫu
```
###### Đồ thị kết quả với khối lượng khác nhau
<div align="center">

![](image/dothi_adc.jpg)

</div>

##### Khi dùng float tính
###### Code thay đổi thành float:
- Thay đổi kiểu dữ liệu cho biến và hàm trong lớp của thư viện
```
class ADCTouchSensor
{
    private:
        float reference;
        ...
	public:
        ...
        float read(unsigned samples = 5);
        float readRaw(unsigned samples = 5);
};
```
- Thay đổi kiểu dữ liệu cho hàm và biến trong hàm readRaw:
```
float ADCTouchSensor::readRaw(unsigned samples) {
    ...
    float total = 0.0;
    ...
    }
    return total / ADCTOUCH_DIVIDER / samples;
}
```
- Thay đổi kiểu dữ liệu cho hàm read:
```
float ADCTouchSensor::read(unsigned samples) {
    if (valid)
        return readRaw(samples) - reference;
    else
        return -10000;
}
```
###### Thời gian đo
```
Thời gian đo 61590 us cho 100 mẫu
```
###### Đồ thị kết quả với khối lượng khác nhau
<div align="center">

![](image/dothi_adc_float.jpg)

</div>

##### Nhận xét, đánh giá, so sánh giữa 2 cách đo bằng int và float:

| Tiêu chí | int | float |
| --------- | --------- | --------- |
| Thời gian đo | Khoảng 60ms cho 100 mẫu| Khoảng 61.5 ms cho 100 mẫu(chậm hơn đo bằng int một khoảng thời gian bé) |
| Đặc điểm | Giá trị trả về từ bộ ADC của vi điều khiển là các số nguyên <br> Khi lấy trung bình cộng hoặc tính toán thuần bằng kiểu int, các phần thập phân sẽ bị cắt bỏ (làm tròn xuống).| Khi thực hiện tính toán giá trị trung bình của 100 mẫu bằng kiểu float, kết quả thu được sẽ giữ lại phần thập phân |
| Kết quả đo | Do làm tròn nên sai số cao, độ chính xác thấp hơn | Ít sai số, độ chính xác cao hơn |

### 5. Nhận xét, đánh giá, so sánh giữa 2 cách đo ADC và RC+timer

| Tiêu chí | ADCTouchSensor | RC+Timer |
| --------- | --------- | --------- |
| Nguyên lý | Dựa trên việc xả điện tụ nội và đo sự phân bố điện tích| Dựa trên việc đo thời gian để tụ điện nạp đạt đến một ngưỡng điện áp xác định qua một điện trở |
| Phần cứng | đơn giản: chỉ cần một chân analog, không cần linh kiện bên ngoài | Phức tạp hơn: cần một điện trở và sơ đồ đấu nối cụ thể với các chân điều khiển |
| Thời gian đo | Nhanh hơn đáng kể: 60ms cho 100 mẫu | Chậm hơn: 400ms cho 100 mẫu |

### 6. Nghiên cứu cảm biến dùng 4 tụ 
#### a. Cấu tạo phần cứng
- 2 Miếng PCB 1 mặt kích thước 48x48(mm) làm bản GND.
- Mạch PCB ở giữa có cấu tạo của 4 tụ
<div align="center">

![](image/so_do_mach.jpg)

</div>  

- Ở giữa 2 bản tụ là lớp đàn hồi cách điện.
#### b. Sơ đồ nguyên lí

<div align="center">

![](image/sodonguyenly.jpg)

</div>  

- 4 chân đo ADC là A1, A2, A3, A4.
- Lớp đàn hồi giữa dày 8mm. 
#### c. Code đo 4 tụ

```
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
```
#### d. Kết quả
##### Thời gian đo
```
Khoảng 116ms cho 100 mẫu đo mỗi tụ
```

##### Khi tác động lực phía tụ 1:
```
   14.14        8.44        7.02        6.87
   16.66        9.84        7.30        7.84
   18.26       10.99        7.64        8.94
   19.49        9.06        7.39        7.00
   18.66        8.87        8.89        6.73
   16.48       10.34        7.37        8.41
   14.37       11.26        6.59       11.25 
   15.83       10.46        8.09        9.08
   18.44        8.43        7.70        8.16
   17.06        9.69        7.89        7.11
```
=> => Giá trị ADC ở Tụ 1 sẽ lớn hơn ở các tụ còn lại, Tụ 3 ở xa tụ 1 nhất nên sẽ ít lực tác động hơn nên sẽ bé nhất, tụ 2 và tụ 4 tương đương nhau  
##### Khi tác động lực phía tụ 2:
```
    7.87       11.38        7.00        1.54
    7.64       13.32        6.55        2.14
    4.66       15.43        4.98        2.58
    7.96       12.75        7.61        0.78
    8.09       12.93        7.17       -0.04   
    6.64       12.62        6.91        0.11
    9.26       11.33        7.73        1.12
    5.39       13.28        6.23        2.63   
    6.12       11.36        7.90       -0.40    
    6.19       12.31        7.35        1.53
```
=> => Giá trị ADC ở Tụ 2 sẽ lớn hơn ở các tụ còn lại, Tụ 4 ở xa tụ 2 nhất nên sẽ ít lực tác động hơn nên sẽ bé nhất, tụ 1 và tụ 3 tương đương nhau
##### Khi tác động lực phía tụ 3:
```
    1.43        6.84       18.50        6.35
    0.87        5.96       16.81        5.27
    1.66        5.51       17.00        5.02
    2.10        5.15       17.15        5.20
    2.06        5.52       17.59        6.34    
    2.72        5.91       16.83        6.41   
    3.22        6.95       16.52        6.51
    2.14        5.57       15.32        6.56
    2.33        5.54       16.04        5.66    
    1.93        5.79       17.46        6.29
```
=> Giá trị ADC ở Tụ 3 sẽ lớn hơn ở các tụ còn lại, Tụ 1 ở xa tụ 3 nhất nên sẽ ít lực tác động hơn nên sẽ bé nhất, tụ 2 và tụ 4 tương đương nhau   

#### Khi tác động lực phía tụ 4:
```      
    9.95        5.59       13.01       18.14
   12.15        6.73       13.94       15.35      
    9.79        7.58       12.23       20.20
   13.20        6.50       14.67       17.61       
   13.56        6.97       12.14       17.08   
    9.49        8.84       11.74       19.63
   13.99        4.77       13.51       18.04
    9.71        8.92       10.15       24.26
    9.89        8.85       11.58       20.32
   14.32        6.87       12.46       17.91
```
=> Giá trị ADC ở Tụ 4 sẽ lớn hơn ở các tụ còn lại, Tụ 2 ở xa tụ 4 nhất nên sẽ ít lực tác động hơn nên sẽ bé nhất, tụ 1 và tụ 3 tương đương nhau    

#### Khi tác động ở giữa
```      
   10.26       17.04       15.96       16.42
   13.18       16.71       15.31       11.29
   15.04       17.48       15.36       15.25
   14.60       17.09       14.08       12.20
   17.23       16.05       15.93       11.22
   10.71       20.10       11.10       12.05   
   13.29       21.14       13.17       17.80
   18.83       17.03       16.79       12.42
   14.67       19.28       15.72       18.46
   15.66       18.99       15.11       12.99   
```
