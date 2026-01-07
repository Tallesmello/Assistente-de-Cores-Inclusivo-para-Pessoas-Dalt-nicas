# 🎨 Assistente de Cores Inclusivo (ESP32 + MQTT)

Projeto IoT desenvolvido com **ESP32**, com foco em **acessibilidade**, destinado a auxiliar pessoas daltônicas na identificação de cores por meio de **feedback visual, sonoro e comunicação MQTT**.

---

## 📌 Visão Geral

O sistema realiza a leitura de sensores RGB (simulados por potenciômetros), avalia as condições do ambiente (luminosidade e distância) e identifica cores de forma **robusta**, garantindo que **qualquer combinação de entrada resulte sempre em uma cor válida**.

As informações são publicadas via **MQTT**, permitindo monitoramento remoto em tempo real.

---

## 🎯 Objetivos do Projeto

- Auxiliar pessoas daltônicas na identificação de cores
- Garantir que nunca exista retorno de “cor indefinida”
- Aplicar conceitos de Internet das Coisas (IoT)
- Utilizar comunicação MQTT com tópicos organizados
- Fornecer feedback visual e sonoro acessível

---

## 🧩 Tecnologias Utilizadas

- **ESP32 (Arduino Framework)**
- **Wokwi Simulator**
- **MQTT (HiveMQ – Broker Público)**
- **PlatformIO**
- **MQTTX / MQTT Explorer**

---

## 🔌 Componentes do Sistema

### 📡 Sensores
| Sensor | Função | Faixa |
|------|------|------|
| Potenciômetro R | Intensidade do vermelho | 0–255 |
| Potenciômetro G | Intensidade do verde | 0–255 |
| Potenciômetro B | Intensidade do azul | 0–255 |
| LDR | Luminosidade do ambiente | 0–4095 |
| HC-SR04 | Distância do objeto | 2–400 cm |

### 🔊 Atuadores
| Atuador | Função |
|------|------|
| LED RGB | Indicação visual da cor |
| Buzzer | Feedback sonoro e alertas |

---

## 🧠 Lógica de Identificação de Cores

A identificação das cores é feita por **faixas de intensidade RGB**, divididas em:

- **Baixo:** 0 – 85  
- **Médio:** 86 – 170  
- **Alto:** 171 – 255  

Cada canal (R, G, B) é classificado em uma faixa, e a combinação dessas faixas define a cor final.

📌 **Essa abordagem garante que qualquer posição dos potenciômetros resulte em uma cor válida**, eliminando estados indefinidos.

---

## ⚠️ Tratamento de Condições Especiais

### 🌑 Ambiente com Pouca Luz
- LED branco piscando
- Buzzer toca 3 vezes
- Alerta publicado via MQTT

### 📏 Objeto Muito Distante
- LED azul piscando
- Buzzer com padrão diferente
- Alerta publicado via MQTT

---

## 📡 Comunicação MQTT

### Broker
- **HiveMQ (broker.hivemq.com)**

### Formato das Mensagens
- **JSON**

### Hierarquia de Tópicos

```text
assistivo/cores/status/cor_detectada
assistivo/cores/status/rgb
assistivo/cores/sensor/luminosidade
assistivo/cores/sensor/distancia
assistivo/cores/alerta
