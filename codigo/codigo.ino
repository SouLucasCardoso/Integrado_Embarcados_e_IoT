#include <Arduino.h>

#define ULTRASSONIC_TRIG 32
#define ULTRASSONIC_ECHO 35
#define LED1 4

// Função básica de leitura
float lerDistanciaBruta() {
  digitalWrite(ULTRASSONIC_TRIG, LOW);
  delayMicroseconds(2);
  
  digitalWrite(ULTRASSONIC_TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(ULTRASSONIC_TRIG, LOW);

  // Lê o pulso com timeout de 30ms
  long duration = pulseIn(ULTRASSONIC_ECHO, HIGH, 30000);
  
  if (duration == 0) return 0.0;
  
  return duration * 0.0343 / 2.0;
}

void TaskTesteSensor(void *pvParameters) {
  for (;;) {
    float distancia = lerDistanciaBruta();

    // Imprime o valor bruto para vermos o que o sensor está enxergando
    Serial.print("Distancia Real: ");
    Serial.print(distancia);
    Serial.println(" cm");

    // Lógica do LED: Acende se detectar algo a menos de 15 cm (e maior que 0 pra ignorar erros)
    if (distancia > 0.0 && distancia < 15.0) {
      digitalWrite(LED1, HIGH); // Acende o LED
    } else {
      digitalWrite(LED1, LOW);  // Apaga o LED
    }

    // Espera meio segundo para não flodar o Monitor Serial
    vTaskDelay(pdMS_TO_TICKS(500));
  }
}

void setup() {
  Serial.begin(115200);
  
  pinMode(ULTRASSONIC_TRIG, OUTPUT);
  pinMode(ULTRASSONIC_ECHO, INPUT);
  pinMode(LED1, OUTPUT);

  digitalWrite(LED1, LOW); // Garante que o LED comece apagado

  Serial.println("Iniciando Teste do Ultrassonico...");

  xTaskCreatePinnedToCore(
    TaskTesteSensor,
    "TaskTesteSensor",
    2048,
    NULL,
    2,
    NULL,
    1
  );
}

void loop() {
  vTaskDelay(pdMS_TO_TICKS(1000));
}