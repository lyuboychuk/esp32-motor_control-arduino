#include <Arduino.h>

#define LED_PIN1 7
#define CNTL_PIN 42
#define ADC_PIN 9

const int               pwmChannel  = 0;
const int               freq        = 5000;
const int               resolution  = 8;
const adc_attenuation_t attenuation = ADC_11db;

void setup() {
  Serial.begin(115200);
  delay(100);
  
  pinMode(LED_PIN1, OUTPUT);
  ledcSetup(pwmChannel, freq, resolution);
  ledcAttachPin(CNTL_PIN, pwmChannel);

  analogReadResolution(resolution);
  analogSetAttenuation(attenuation);
}

void loop() {
  digitalWrite(LED_PIN1,HIGH);
  int adcValue = 0;
  while (true)
  {    
    adcValue = analogRead(ADC_PIN);
    ledcWrite(pwmChannel, adcValue);  
    Serial.printf("ADC Value:, %d\n", adcValue);  
    delay(100);
  }
}

