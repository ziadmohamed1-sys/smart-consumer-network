#include <LiquidCrystal.h>

// [1] إعدادات الشاشة حسب صورتك في البروتس 
const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

// [2] تعريف المنافذ
const int currentPin = A0; // منفذ حساس التيار
const int voltPin = A1;    // منفذ مقسم الجهد الجديد
const int buzzerPin = 7;   // منفذ البازر

void setup() {
  Serial.begin(9600); // تفعيل السيريال [cite: 2]
  lcd.begin(16, 2);   // تهيئة الشاشة [cite: 1]
  
  pinMode(buzzerPin, OUTPUT);
  
  lcd.print("Volt & Amp Meter");
  delay(1500);
  lcd.clear();
}

void loop() {
  // [3] قياس التيار (Amps) [cite: 2, 3]
  int ampRaw = analogRead(currentPin);
  float ampVolt = ampRaw * (5.0 / 1023.0);
  float currentAmps = (ampVolt - 2.5) / 0.185; // Current = Amps [cite: 1]

  // [4] قياس الجهد (Volt) باستخدام مقسم جهد
  // سنفترض أن مقسم الجهد يقلل الجهد بمعدل 11 (مثل 10k و 1k)
  int voltRaw = analogRead(voltPin);
  float measuredVolt = voltRaw * (5.0 / 1023.0) * 11.0; 

  // [5] العرض على شاشة الـ LCD [cite: 1]
  lcd.setCursor(0, 0);
  lcd.print("V: "); lcd.print(measuredVolt, 1); lcd.print("V ");
  
  lcd.setCursor(8, 0); // الانتقال لنفس السطر لعرض التيار
  lcd.print("I: "); lcd.print(currentAmps, 2); lcd.print("A");

  // [6] التنبيه بالحمل الزائد (Overload)
  lcd.setCursor(0, 1);
  if (currentAmps > 2.0) {
    digitalWrite(buzzerPin, HIGH);
    lcd.print("!! OVERLOAD !!  ");
  } else {
    digitalWrite(buzzerPin, LOW);
    lcd.print("Status: Normal  ");
  }

  // [7] الإرسال للسيريال [cite: 2]
  Serial.print("Volt: "); Serial.print(measuredVolt);
  Serial.print("V | Current: "); Serial.print(currentAmps);
  Serial.println(" A");

  delay(500); 
}