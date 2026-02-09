#include <FastLED.h>

#define NUM_LEDS 21
#define DATA_PIN 12
CRGB leds[NUM_LEDS];

#define HC_TRIG 4
#define HC_ECHO 5

float smoothDist = 50.0;

void setup() {
  Serial.begin(115200);
  pinMode(HC_TRIG, OUTPUT);
  pinMode(HC_ECHO, INPUT);
  
  FastLED.addLeds<WS2811, DATA_PIN, RGB>(leds, NUM_LEDS);
  FastLED.setBrightness(100);
  
  // Тест: если при старте зажглось синим — железо ленты ОК
  fill_solid(leds, NUM_LEDS, CRGB::Blue);
  FastLED.show();
  delay(500);
  FastLED.clear();
  FastLED.show();
  
  Serial.println("Ready!");
}

void loop() {
  // Прямой опрос датчика без библиотек
  digitalWrite(HC_TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(HC_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(HC_TRIG, LOW);
  
  // Тайм-аут 20мс, чтобы не зависать, если впереди пустота
  long duration = pulseIn(HC_ECHO, HIGH, 20000); 
  float rawDist = duration / 58.2; // см

  if (rawDist <= 0 || rawDist > 100) rawDist = 100;

  // Сглаживание
  smoothDist += (rawDist - smoothDist) * 0.1;

  // Логика: 5см (все 21) -> 50см (0)
  float val = map(constrain(smoothDist * 10, 50, 500), 50, 500, NUM_LEDS * 10, 0);
  float ledCount = val / 10.0;

  FastLED.clear();
  for (int i = 0; i < NUM_LEDS; i++) {
    if (i < (int)ledCount) {
      leds[i] = CRGB::Red;
    } else if (i < (int)ledCount + 1) {
      int b = (ledCount - (int)ledCount) * 255;
      leds[i] = CRGB::Red;
      leds[i].nscale8(b);
    }
  }

  FastLED.show();
  
  // Отладка в порт
  Serial.print("Dist: "); Serial.println(smoothDist);
  delay(30);
}
