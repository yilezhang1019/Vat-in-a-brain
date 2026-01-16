const int GSR_PIN = A1;          // 使用 Arduino Uno 的模拟输入引脚（如 A0）
int sensorValue = 0;             // 用于存储读取到的 GSR 值
int threshold = 0;               // GSR 的基线值
int difference = -1000;          // 差值
unsigned long highStartMillis = 0;  // sensorValue > 20 的起始时间
unsigned long lowStartMillis = 0;   // sensorValue < 20 的起始时间
const unsigned long highDuration = 1000; // 1 秒阈值测量等待时间
const unsigned long lowDuration = 2000;  // 2 秒阈值重置等待时间

unsigned long detectionStartMillis = 0; // 记录检测开始的时间
bool detectionStarted = false;         // 标志检测是否已经开始

void setup() {
  Serial.begin(9600);  // 初始化串口通讯，波特率为9600
  randomSeed(analogRead(0));  // 初始化随机种子（可用未接入引脚）
}

void loop() {
  int randomValue = random(-600, -499);
  sensorValue = analogRead(GSR_PIN);  // 从 GSR 传感器读取值

  // 如果 sensorValue > 20 并保持超过 1 秒
  if (sensorValue > 20) {
    if (!detectionStarted) {
      detectionStartMillis = millis();  // 记录开始时间
      detectionStarted = true;
    }

    if (highStartMillis == 0) {
      highStartMillis = millis();  // 记录高值起始时间
    }

    if (millis() - highStartMillis >= highDuration && threshold == 0) {
      long sum = 0;  // 用于计算基线的累加值
      // 测量基线
      for (int i = 0; i < 500; i++) {
        sensorValue = analogRead(GSR_PIN);  // 从 GSR 传感器读取值
        sum += sensorValue;
        delay(5);  // 每 5 毫秒采集一次
      }
      threshold = sum / 500;  // 计算基线值
      Serial.print("Threshold calculated: ");
      Serial.println(threshold);
    }

    if (threshold != 0) {
      difference = sensorValue - threshold;  // 计算差值
      Serial.println(threshold);

      // 如果检测开始后的时间小于 10 秒
      if (millis() - detectionStartMillis <= 10000) {
        Serial.println(randomValue); // 输出固定值 -500
      } else {
        Serial.println(difference); // 超过 10 秒后输出 difference
      }
      // delay(100);  // 每 100 毫秒更新一次
    }

    lowStartMillis = 0;  // 重置低值时间
  } 
  // 如果 sensorValue < 20 并保持超过 2 秒
  else {
    if (lowStartMillis == 0) {
      lowStartMillis = millis();  // 记录低值起始时间
    }
    if (millis() - lowStartMillis >= lowDuration) {
      threshold = 0;
      difference = -1000;
      detectionStarted = false; // 重置检测状态
      Serial.println(threshold);
      Serial.println(difference);
      
      
      lowStartMillis = 0;  // 重置低值时间
    }
    highStartMillis = 0;  // 重置高值时间
    
  }

  delay(100);  // 数据采集间隔
}