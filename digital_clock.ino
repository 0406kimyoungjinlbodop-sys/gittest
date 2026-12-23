#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

// LCD 주소가 0x27에서 안 나오면 0x3F로 변경
LiquidCrystal_I2C lcd(0x27, 16, 2);

#define DHTPIN D6      // DHT11 데이터 핀
#define DHTTYPE DHT11
#define BUZZER_PIN D5  // 부저 + 핀

DHT dht(DHTPIN, DHTTYPE);

int hours = 12;
int minutes = 0;
int seconds = 0;
unsigned long lastTick = 0;

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);

  Wire.begin(D2, D1); // SDA = D2, SCL = D1
  lcd.init();
  lcd.backlight();
  dht.begin();

  tone(BUZZER_PIN, 1000, 120);
}

void loop() {
  unsigned long now = millis();
  if (now - lastTick >= 1000) {
    lastTick += 1000;

    seconds++;
    if (seconds >= 60) {
      seconds = 0;
      minutes++;
      if (minutes >= 60) {
        minutes = 0;
        hours = (hours + 1) % 24;
      }
    }

    float temp = dht.readTemperature();
    float humi = dht.readHumidity();

    char timeBuf[9];
    snprintf(timeBuf, sizeof(timeBuf), "%02d:%02d:%02d", hours, minutes, seconds);

    lcd.setCursor(0, 0);
    lcd.print("Time: ");
    lcd.print(timeBuf);
    lcd.print("  ");

    lcd.setCursor(0, 1);
    if (!isnan(temp) && !isnan(humi)) {
      lcd.print("T:");
      lcd.print((int)temp);
      lcd.print("C H:");
      lcd.print((int)humi);
      lcd.print("%    ");
    } else {
      lcd.print("DHT11 Check...  ");
    }
  }
}