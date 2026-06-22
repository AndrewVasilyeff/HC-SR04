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
  
  fill_solid(leds, NUM_LEDS, CRGB::Blue);   // Тест: если при старте зажглось синим — железо ленты ОК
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
  
  // Увеличили тайм-аут до 35мс, чтобы звук успевал вернуться с 3 метров
  long duration = pulseIn(HC_ECHO, HIGH, 35000); 
  float rawDist = duration / 58.2; // см

  // Изменили ограничение: теперь датчик видит до 300 см
  if (rawDist <= 0 || rawDist > 300) rawDist = 300;

  // Сглаживание (оставляем как было для плавности)
  smoothDist += (rawDist - smoothDist) * 0.1;

  // Новая логика: 5см (все 21 LED горят) -> 300см (все погасли)
  // Переводим сантиметры в миллиметры: от 50 мм до 3000 мм
  float val = map(constrain(smoothDist * 10, 50, 3000), 50, 3000, NUM_LEDS * 10, 0);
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
  
  // Увеличили паузу до 60мс. Датчику HC-SR04 нужно время между запущенными эхо-волнами,
  // иначе эхо от прошлых замеров будет мешать новым.
  delay(60); 
}
