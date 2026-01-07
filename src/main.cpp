/****************************************************
 *  Projeto: Assistente de Cores Inclusivo
 *  Plataforma: ESP32 (Arduino Framework)
 *  Simulação: Wokwi
 *  Comunicação: MQTT (HiveMQ)
 *  Autor: Talles Mello
 ****************************************************/

#include <WiFi.h>
#include <PubSubClient.h>

/* ================= WIFI ================= *//
const char* ssid = "Wokwi-GUEST";
const char* password = "";

/* ================= MQTT ================= */
const char* mqttServer = "broker.hivemq.com";
const int mqttPort = 1883;
const char* clientID = "ESP32-Talles-Cores";

/* ================= PINOS ================= */
#define POT_R 34
#define POT_G 35
#define POT_B 32

#define LED_R 25
#define LED_G 26
#define LED_B 27

#define BUZZER 14
#define LDR_PIN 33
#define TRIG_PIN 5
#define ECHO_PIN 18

/* ================= LIMITES ================= */
#define LIMITE_LUZ_BAIXA 1200
#define LIMITE_DISTANCIA 150

WiFiClient espClient;
PubSubClient client(espClient);

/* ================= FUNÇÕES ================= */

// Normaliza ADC (0–4095) para RGB (0–255)
int normalizar(int valor) {
  return map(valor, 0, 4095, 0, 255);
}

// Mede distância
long medirDistancia() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duracao = pulseIn(ECHO_PIN, HIGH, 30000);
  if (duracao == 0) return 999;
  return duracao * 0.034 / 2;
}

// Buzzer
void beep(int vezes, int tempo) {
  for (int i = 0; i < vezes; i++) {
    digitalWrite(BUZZER, HIGH);
    delay(tempo);
    digitalWrite(BUZZER, LOW);
    delay(tempo);
  }
}

// Piscar LED
void piscarLED(int r, int g, int b, int vezes) {
  for (int i = 0; i < vezes; i++) {
    analogWrite(LED_R, r);
    analogWrite(LED_G, g);
    analogWrite(LED_B, b);
    delay(300);
    analogWrite(LED_R, 0);
    analogWrite(LED_G, 0);
    analogWrite(LED_B, 0);
    delay(300);
  }
}

// WiFi
void conectarWiFi() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(500);
}

// MQTT
void conectarMQTT() {
  while (!client.connected()) {
    client.connect(clientID);
    delay(500);
  }
}

/**
 * 🎨 DETECÇÃO DE COR POR FAIXAS
 */
String detectarCor(int r, int g, int b) {

  // Classificação por faixa
  int rF = (r <= 85) ? 0 : (r <= 170) ? 1 : 2;
  int gF = (g <= 85) ? 0 : (g <= 170) ? 1 : 2;
  int bF = (b <= 85) ? 0 : (b <= 170) ? 1 : 2;

  // Combinações principais
  if (rF == 2 && gF == 0 && bF == 0) return "Vermelho";
  if (rF == 0 && gF == 2 && bF == 0) return "Verde";
  if (rF == 0 && gF == 0 && bF == 2) return "Azul";

  if (rF == 2 && gF == 2 && bF == 0) return "Amarelo";
  if (rF == 0 && gF == 2 && bF == 2) return "Ciano";
  if (rF == 2 && gF == 0 && bF == 2) return "Magenta";

  if (rF == 2 && gF == 1 && bF == 0) return "Laranja";
  if (rF == 1 && gF == 0 && bF == 2) return "Roxo";
  if (rF == 2 && gF == 1 && bF == 2) return "Rosa";

  if (rF == 2 && gF == 2 && bF == 2) return "Branco";
  if (rF == 0 && gF == 0 && bF == 0) return "Preto";

  // Qualquer outra combinação
  return "Cinza";
}

void setup() {
  Serial.begin(115200);

  pinMode(LED_R, OUTPUT);
  pinMode(LED_G, OUTPUT);
  pinMode(LED_B, OUTPUT);
  pinMode(BUZZER, OUTPUT);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  conectarWiFi();
  client.setServer(mqttServer, mqttPort);
  conectarMQTT();
}

/* ================= LOOP ================= */
void loop() {
  if (!client.connected()) conectarMQTT();
  client.loop();

  int r = normalizar(analogRead(POT_R));
  int g = normalizar(analogRead(POT_G));
  int b = normalizar(analogRead(POT_B));

  int luz = analogRead(LDR_PIN);
  long distancia = medirDistancia();

  // Pouca luz
  if (luz < LIMITE_LUZ_BAIXA) {
    piscarLED(255, 255, 255, 3);
    beep(3, 200);
    client.publish("assistivo/cores/alerta",
      "{ \"tipo\": \"luminosidade\", \"mensagem\": \"Ambiente escuro\" }");
    delay(1500);
    return;
  }

  // Distância grande
  if (distancia > LIMITE_DISTANCIA) {
    piscarLED(0, 0, 255, 2);
    beep(2, 300);
    client.publish("assistivo/cores/alerta",
      "{ \"tipo\": \"distancia\", \"mensagem\": \"Objeto distante\" }");
    delay(1500);
    return;
  }

  // Cor SEMPRE definida
  String cor = detectarCor(r, g, b);

  analogWrite(LED_R, r);
  analogWrite(LED_G, g);
  analogWrite(LED_B, b);
  beep(1, 150);

  client.publish("assistivo/cores/status/cor_detectada",
    ("{ \"cor\": \"" + cor + "\" }").c_str());

  client.publish("assistivo/cores/status/rgb",
    ("{ \"r\": " + String(r) +
     ", \"g\": " + String(g) +
     ", \"b\": " + String(b) + " }").c_str());

  delay(1500);
}
