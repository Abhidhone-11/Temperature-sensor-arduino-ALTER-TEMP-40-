temp*************************
#include <Wire.h>
#include <DHT.h>

#define LCD_ADDR 0x3E

#define DHTPIN 2
#define DHTTYPE DHT11
#define BUZZER_PIN 8

#define TEMP_LIMIT 40   // trigger at 40°C

DHT dht(DHTPIN, DHTTYPE);

// ---------- LCD FUNCTIONS ----------
void lcdCommand(byte cmd) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(0x00);
  Wire.write(cmd);
  Wire.endTransmission();
  delay(2);
}

void lcdData(byte data) {
  Wire.beginTransmission(LCD_ADDR);
  Wire.write(0x40);
  Wire.write(data);
  Wire.endTransmission();
  delay(2);
}

void lcdInit() {
  delay(50);
  lcdCommand(0x38);
  lcdCommand(0x39);
  lcdCommand(0x14);
  lcdCommand(0x70);
  lcdCommand(0x56);
  lcdCommand(0x6C);
  delay(200);
  lcdCommand(0x38);
  lcdCommand(0x0C);
  lcdCommand(0x01);
}

void lcdSetCursor(byte col, byte row) {
  byte row_offsets[] = {0x80, 0xC0};
  lcdCommand(row_offsets[row] + col);
}

void lcdPrint(const char *str) {
  while (*str) lcdData(*str++);
}

void lcdPrintNum(int num) {
  char buf[10];
  itoa(num, buf, 10);
  lcdPrint(buf);
}
// ----------------------------------

void setup() {
  Wire.begin();
  lcdInit();
  dht.begin();

  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(BUZZER_PIN, HIGH); // 🔴 OFF initially

  lcdSetCursor(0,0);
  lcdPrint("TEMP MONITOR");
}

void loop() {

  float temp = dht.readTemperature();

  if (isnan(temp)) {
    lcdSetCursor(0,1);
    lcdPrint("Sensor Error ");
    digitalWrite(BUZZER_PIN, HIGH); // OFF
    delay(2000);
    return;
  }

  int t = (int)temp;

  lcdSetCursor(0,1);
  lcdPrint("Temp:");
  lcdPrintNum(t);
  lcdPrint("C   ");

  // 🔥 CORRECT BUZZER LOGIC (ACTIVE LOW)
  if (t >= TEMP_LIMIT) {
    digitalWrite(BUZZER_PIN, LOW);   // ON
  } else {
    digitalWrite(BUZZER_PIN, HIGH);  // OFF
  }

  delay(2000);
}
********************************************************

40 drg c high buzzer
