#include <DHTesp.h>

// [핀 설정] 배선 이미지 기준 최적화
const int DHT_PIN = 5;          // DHT22 데이터 핀
const int MOISTURE_PIN = 4;     // 가변저항(함수율) 신호 핀

// RGB LED 핀 (이미지 배선 위치 반영)
const int LED_R = 13; 
const int LED_G = 12; 
const int LED_B = 22; 

DHTesp dht;

void setup() {
  Serial.begin(115200);
  
  // 센서 및 LED 초기화
  dht.setup(DHT_PIN, DHTesp::DHT22);
  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  
  Serial.println(">>> 곰팡이/결로 진단 인프라 가동 중...");
}

// LED 색상을 제어하는 함수 (공통 캐소드 기준)
void setColor(int r, int g, int b) {
  digitalWrite(LED_R, r);
  digitalWrite(LED_G, g);
  digitalWrite(LED_B, b);
}

void loop() {
  float temp = dht.getTemperature();
  float hum = dht.getHumidity();
  int rawMoisture = analogRead(MOISTURE_PIN);
  float moisturePercent = map(rawMoisture, 0, 4095, 0, 100);

  // 이슬점 계산
  float a = 17.27;
  float b = 237.7;
  float gamma = ((a * temp) / (b + temp)) + log(hum / 100.0);
  float dewPoint = (b * gamma) / (a - gamma);

  // 시리얼 로그 출력 (인프라 모니터링 스타일)
  Serial.print("[LOG] 온도:"); Serial.print(temp, 1);
  Serial.print("°C | 습도:"); Serial.print(hum, 0);
  Serial.print("% | 벽면함수율:"); Serial.print(moisturePercent, 0);
  Serial.print("% | 이슬점:"); Serial.println(dewPoint, 1);

  // --- 상태 판별 및 LED 제어 ---
  if (moisturePercent > 70.0) {
    // [위험] 빨간색: 누수 또는 곰팡이 고위험
    setColor(HIGH, LOW, LOW);
    Serial.println(">> [CRITICAL] 빨간색 점등: 누수/곰팡이 위험!");
  } 
  else if (temp <= dewPoint + 2.0) {
    // [주의] 노란색(R+G): 결로 발생 가능성
    setColor(HIGH, HIGH, LOW);
    Serial.println(">> [CAUTION] 노란색 점등: 결로 주의!");
  } 
  else {
    // [정상] 초록색: 쾌적함
    setColor(LOW, HIGH, LOW);
    Serial.println(">> [NORMAL] 초록색 점등: 상태 양호");
  }

  Serial.println("--------------------------------------------------");
  delay(2000);
}
