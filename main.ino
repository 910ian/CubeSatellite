#define HWSerial Serial1

const int M0_PIN = 5;   // 橘線
const int M1_PIN = 4;   // 黃線

void setup() {
  //先設定 E22 模式：M0=LOW, M1=LOW → 傳輸模式
  pinMode(M0_PIN, OUTPUT);
  pinMode(M1_PIN, OUTPUT);
  digitalWrite(M0_PIN, LOW);
  digitalWrite(M1_PIN, LOW);

  Serial.begin(9600);
  HWSerial.begin(9600);

  //最多等電腦 4 秒，不會永遠卡住
  while (!Serial && millis() < 4000);

  delay(200);  //給 E22 一點時間切換模式

  Serial.println("傳輸模式就緒，可以開始打字了");
}

void loop() {
  if (HWSerial.available()) {
    Serial.write(HWSerial.read());
  }
  if (Serial.available()) {
    HWSerial.write(Serial.read());
  }
}
