// UIAPduino HC-SR04 Sample program
int trig = 5; // 出力ピン
int echo = 9; // 入力ピン
int led  = 2;  // 結果表示用 LED ピン

// micros() のローカル実装
// CH32V003 の SysTick はアップカウントだが Arduino 実装がダウンカウント前提のため修正
uint32_t myMicros() 
{
  uint32_t ms0 = millis();
  uint32_t cnt = SysTick->CNT;       // アップカウント (0 → CMP)
  uint32_t ms1 = millis();
  uint32_t tms = SysTick->CMP + 1;
  if (ms1 != ms0) {
    return ms1 * 1000;               // tick 跨ぎは ms1 を使用
  }
  return ms0 * 1000 + (cnt * 1000) / tms;
}

uint32_t myPulseIn(int pin) 
{
  uint32_t count;

  count = 0;
  while (digitalRead(pin) == LOW) {   // パルス開始待ち
    if (++count > 100000) return 0;   // タイムアウト
  }
  uint32_t t_start = myMicros();
  count = 0;
  while (digitalRead(pin) == HIGH) {  // パルス終了待ち
    if (++count > 100000) return 0;
  }

  return myMicros() - t_start;        // パルス幅 (μs)
}

void setup() 
{
  pinMode(trig, OUTPUT);
  pinMode(echo, INPUT);
  pinMode(led, OUTPUT);
  Serial.begin(115200);
}

void loop() 
{
  digitalWrite(trig, LOW);
  delayMicroseconds(1);
  digitalWrite(trig, HIGH);    // 超音波を出力
  delayMicroseconds(11);
  digitalWrite(trig, LOW);     // 出力終了
  uint32_t t = myPulseIn(echo);
  uint32_t kyori = t * 17 / 1000;     // 距離を計算
  Serial.println(kyori);
  if (kyori > 10) {            // 計算結果で出力
    digitalWrite(led, HIGH);
  } else {
    digitalWrite(led, LOW);
  }
  delay(500);
}
