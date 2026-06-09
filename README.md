# 🔥 FireWatch — Sistema de Detecção Precoce de Queimadas

> Solução embarcada com Arduino para monitoramento ambiental e alerta de incêndios  
> **FIAP — Global Solution 2026 | 1º Semestre | Edge Computing & Computer Systems**

---

## 📌 Descrição do Projeto

O **FireWatch** é um sistema de monitoramento ambiental em tempo real desenvolvido com Arduino Uno. Inspirado na tecnologia de sensoriamento remoto satelital, o dispositivo atua como um **nó de borda (edge node)** instalado em campo — florestas, áreas rurais ou perímetros urbanos — capturando dados ambientais continuamente e emitindo alertas imediatos quando detecta condições de risco de queimada.

O projeto integra leitura de temperatura, umidade e concentração de fumaça para classificar o ambiente em três níveis de risco, comunicando o estado ao operador por meio de display LCD, LEDs coloridos e buzzer sonoro. As leituras são transmitidas via Serial em formato **JSON**, preparando o dispositivo para futura integração IoT via HTTP.

---

## 🎯 Objetivo da Solução

Detectar precocemente condições favoráveis ao surgimento ou propagação de queimadas, permitindo uma resposta rápida de equipes de combate a incêndio e reduzindo o impacto ambiental e humano causado pelo fogo descontrolado.

**ODS relacionados:**
- 🌍 ODS 13 — Ação contra a mudança global do clima
- 🏙️ ODS 11 — Cidades e comunidades sustentáveis
- 🌿 ODS 15 — Vida terrestre

---

## 🧰 Componentes Utilizados

| Componente | Quantidade | Função | Pino Arduino |
|---|---|---|---|
| Arduino Uno | 1 | Microcontrolador principal | — |
| DHT22 | 1 | Leitura de temperatura e umidade | D6 |
| Sensor MQ-2 (analógico) | 1 | Detecção de fumaça/gás | A1 |
| Display LCD 16x2 I2C | 1 | Exibição dos dados em tempo real | A4 (SDA), A5 (SCL) |
| LED Verde | 1 | Indicador visual — Estado NORMAL | D7 |
| LED Amarelo | 1 | Indicador visual — Estado ATENÇÃO | D8 |
| LED Vermelho | 1 | Indicador visual — Estado ALERTA | D9 |
| Buzzer | 1 | Alarme sonoro | D10 |
| Resistor 220Ω | 3 | Proteção dos LEDs | — |
| Protoboard + fios | — | Conexões do circuito | — |

---

## ⚙️ Explicação do Funcionamento

O sistema lê os sensores a cada **2 segundos** e classifica o ambiente em um dos três estados:

| Estado | Condição | LED | Buzzer | LCD |
|---|---|---|---|---|
| 😊 **NORMAL** | Temp < 38°C **e** Umidade > 30% **e** Fumaça < 300 | 🟢 Verde | Silêncio | `STATUS: NORMAL` |
| 😐 **ATENÇÃO** | Temp ≥ 38°C **ou** Umidade ≤ 30% **ou** Fumaça ≥ 300 | 🟡 Amarelo | Bipe curto | `STATUS: ATENCAO` |
| 😢 **ALERTA** | Temp ≥ 55°C **ou** Umidade ≤ 15% **ou** Fumaça ≥ 600 | 🔴 Vermelho | Alarme contínuo | `STATUS: ALERTA!` |

O display LCD exibe **caracteres customizados** (carinhas e ícone de chama) e mostra temperatura, umidade e status em tempo real. Cada leitura é transmitida pelo **Serial Monitor em formato JSON**, estruturado para futura integração com APIs e sistemas IoT:

```json
{
  "device": "firewatch-01",
  "leitura": 1,
  "timestamp": 4023,
  "sensores": {
    "temperatura_c": 24.0,
    "umidade_pct": 40,
    "fumaca_raw": 210
  },
  "status": "NORMAL",
  "alertas": {
    "led_verde": true,
    "led_amarelo": false,
    "led_vermelho": false,
    "buzzer_ativo": false
  }
}
```

---

## 🔌 Estrutura do Circuito

```
Arduino Uno
├── D6   → DHT22 (dados)
├── A1   → MQ-2 AOUT (fumaça analógica)
├── A4   → LCD SDA (I2C)
├── A5   → LCD SCL (I2C)
├── D7   → Resistor 220Ω → LED Verde
├── D8   → Resistor 220Ω → LED Amarelo
├── D9   → Resistor 220Ω → LED Vermelho
├── D10  → Buzzer
├── 5V   → VCC (DHT22, MQ-2, LCD)
└── GND  → GND (todos os componentes)
```

---

## 🚀 Instruções de Execução

### Simulação no Wokwi

1. Acesse a simulação pelo link abaixo
2. Clique em ▶️ **Start Simulation**
3. Para testar os estados:
   - Clique no **DHT22** e altere temperatura/umidade
   - Gire o **potenciômetro** para simular concentração de fumaça
4. Acompanhe os logs JSON no **Serial Monitor** (9600 baud)

### Bibliotecas necessárias

Instale via Library Manager no Wokwi ou Arduino IDE:
- `DHT sensor library` — Adafruit
- `LiquidCrystal I2C`
- `ArduinoJson`

---

## 🔗 Links

| Recurso | Link |
|---|---|
| 🎬 Vídeo da solução | [Assistir no YouTube](https://youtu.be/hrPB2oh0k1s?si=-tSMOvizZIiyQe-c) |
| ⚡ Simulação Wokwi | [Abrir no Wokwi](https://wokwi.com/projects/465217635360124929) |

---

## 📁 Estrutura do Repositório

```
firewatch-edge/
├── firewatch.ino     # Código fonte Arduino C++
├── diagram.json      # Diagrama do circuito (Wokwi)
├── libraries.txt     # Bibliotecas necessárias
└── README.md         # Documentação do projeto
```

---

## 👥 Integrantes do Grupo

| Nome Completo | RM |
|---|---|
| Enzo Franco Rodrigues da Silva | RM569652 |
| Matheus Soares Amorim | RM569422 |
| Renato Mendes Ruiz | RM569597 |
| Gustavo Roberto Martins | RM568987 |
| Julia Moreira Rodrigues | RM566706 |

**Turma:** 1ESPW | **Professor:** Paulo Marcotti / Lucas Demetrius  
**Disciplina:** Edge Computing & Computer Systems | **Semestre:** 1º/2026

---

> *"O código que move o universo começa com um sensor no campo."*
