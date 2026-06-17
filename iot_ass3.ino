#include <DHT.h>

#define VIBRATION_PIN 34
#define RAIN_PIN 35
#define LDR_PIN 32
#define DHTPIN 4
#define DHTTYPE DHT11

DHT dht(DHTPIN, DHTTYPE);

int vibrationCount = 0;
unsigned long startTime;
unsigned long windowTime = 10000;

void setup() {
  Serial.begin(115200);

  pinMode(VIBRATION_PIN, INPUT);
  pinMode(RAIN_PIN, INPUT);
  pinMode(LDR_PIN, INPUT);

  dht.begin();
  startTime = millis();
}

void loop() {

  if (digitalRead(VIBRATION_PIN) == HIGH) {
    vibrationCount++;
  }

  if (millis() - startTime >= windowTime) {

    float duration = windowTime / 1000.0;
    float frequency = vibrationCount / duration;

    int rain_value = analogRead(RAIN_PIN);
    int ldr_value = analogRead(LDR_PIN);

    float temp = dht.readTemperature();
    float humidity = dht.readHumidity();

    int time_window = 10;

    Serial.print(time_window);
    Serial.print(",");
    Serial.print(vibrationCount);
    Serial.print(",");
    Serial.print(duration);
    Serial.print(",");
    Serial.print(frequency);
    Serial.print(",");
    Serial.print(rain_value);
    Serial.print(",");
    Serial.print(ldr_value);
    Serial.print(",");
    Serial.print(temp);
    Serial.print(",");
    Serial.println(humidity);

    vibrationCount = 0;
    startTime = millis();
  }

  delay(100);
}