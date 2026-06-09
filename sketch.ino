// ============================================================
// FireWatch — Sistema de Detecção de Queimadas
// Edge Computing & Computer Systems — FIAP Global Solution 2026
// Sensor: DHT22 (temperatura + umidade) + MQ-2 (fumaça)
// Display: LCD 16x2 via I2C (endereço 0x27)
// Saída Serial: JSON (ArduinoJson) — pronto para IoT
// ============================================================

#include <DHT.h>
#include <LiquidCrystal_I2C.h>
#include <ArduinoJson.h>

// --- Pinos ---
#define PINO_DHT    6
#define TIPO_DHT    DHT22
const int PINO_FUMACA  = A1;
const int PINO_LED_OK  = 7;
const int PINO_LED_AV  = 8;
const int PINO_LED_AL  = 9;
const int PINO_BUZZER  = 10;

// --- Objetos ---
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(PINO_DHT, TIPO_DHT);

// --- Caracteres customizados ---
byte carinhaFeliz[8]   = { 0b00000, 0b01010, 0b01010, 0b00000, 0b10001, 0b01110, 0b00000, 0b00000 };
byte carinhaAtencao[8] = { 0b00000, 0b01010, 0b01010, 0b00000, 0b11111, 0b00000, 0b00000, 0b00000 };
byte carinhaCritica[8] = { 0b00000, 0b01010, 0b01010, 0b00000, 0b01110, 0b10001, 0b00000, 0b00000 };
byte iconeChama[8]     = { 0b00100, 0b01110, 0b01110, 0b11111, 0b11111, 0b01110, 0b00100, 0b00000 };

// --- Limiares ---
const float TEMP_ATENCAO = 38.0;
const float TEMP_ALERTA  = 55.0;
const float UMID_ATENCAO = 30.0;
const float UMID_ALERTA  = 15.0;
const int   FUMA_ATENCAO = 300;
const int   FUMA_ALERTA  = 600;

// --- Estados ---
enum Estado { NORMAL, ATENCAO, ALERTA };
Estado estadoAtual    = NORMAL;
Estado estadoAnterior = NORMAL;

unsigned long ultimaLeitura    = 0;
unsigned long contadorLeituras = 0;
const unsigned long INTERVALO  = 2000;

// --- Funções ---

void lerDHT(float &temp, float &umidade) {
  temp    = dht.readTemperature();
  umidade = dht.readHumidity();
  if (isnan(temp) || isnan(umidade)) {
    Serial.println("{\"erro\": \"falha na leitura do DHT22\"}");
    temp = umidade = -1;
  }
}

int lerFumaca() {
  return analogRead(PINO_FUMACA);
}

Estado avaliarEstado(float temp, float umidade, int fumaca) {
  if (temp >= TEMP_ALERTA || fumaca >= FUMA_ALERTA || umidade <= UMID_ALERTA)
    return ALERTA;
  if (temp >= TEMP_ATENCAO || fumaca >= FUMA_ATENCAO || umidade <= UMID_ATENCAO)
    return ATENCAO;
  return NORMAL;
}

void atualizarLEDs(Estado estado) {
  digitalWrite(PINO_LED_OK, estado == NORMAL  ? LOW : HIGH);
  digitalWrite(PINO_LED_AV, estado == ATENCAO ? LOW : HIGH);
  digitalWrite(PINO_LED_AL, estado == ALERTA  ? LOW : HIGH);
}

void atualizarBuzzer(Estado estado) {
  if (estado == ALERTA)       tone(PINO_BUZZER, 1000, 500);
  else if (estado == ATENCAO) tone(PINO_BUZZER, 500,  200);
  else                        noTone(PINO_BUZZER);
}

void exibirLCD(float temp, float umidade, int fumaca, Estado estado) {
  lcd.clear();
  lcd.setCursor(0, 0);
  if (estado == NORMAL)  lcd.write(0);
  if (estado == ATENCAO) lcd.write(1);
  if (estado == ALERTA)  lcd.write(2);
  lcd.print(" T:");
  lcd.print(temp, 1);
  lcd.print("C");
  lcd.setCursor(10, 0);
  lcd.print("U:");
  if ((int)umidade < 10) lcd.print("0");
  lcd.print((int)umidade);
  lcd.print("%");
  lcd.setCursor(0, 1);
  if (estado == NORMAL) {
    lcd.print("  STATUS:NORMAL ");
  } else if (estado == ATENCAO) {
    lcd.write(3);
    lcd.print(" STATUS:ATENCAO ");
  } else {
    lcd.write(3);
    lcd.print(" STATUS:ALERTA! ");
    lcd.write(3);
  }
}

void exibirSerial(float temp, float umidade, int fumaca, Estado estado) {
  StaticJsonDocument<256> doc;

  doc["device"]    = "firewatch-01";
  doc["leitura"]   = (int)contadorLeituras;
  doc["timestamp"] = (unsigned long)millis();

  JsonObject sensores = doc.createNestedObject("sensores");
  sensores["temperatura_c"] = (float)((int)(temp * 10)) / 10.0;
  sensores["umidade_pct"]   = (int)umidade;
  sensores["fumaca_raw"]    = fumaca;

  if (estado == NORMAL)       doc["status"] = "NORMAL";
  else if (estado == ATENCAO) doc["status"] = "ATENCAO";
  else                        doc["status"] = "ALERTA";

  JsonObject alertas = doc.createNestedObject("alertas");
  alertas["led_verde"]    = (estado == NORMAL);
  alertas["led_amarelo"]  = (estado == ATENCAO);
  alertas["led_vermelho"] = (estado == ALERTA);
  alertas["buzzer_ativo"] = (estado != NORMAL);

  serializeJsonPretty(doc, Serial);
  Serial.println();
}

// --- Setup ---
void setup() {
  Serial.begin(9600);
  dht.begin();

  lcd.init();
  lcd.backlight();
  lcd.createChar(0, carinhaFeliz);
  lcd.createChar(1, carinhaAtencao);
  lcd.createChar(2, carinhaCritica);
  lcd.createChar(3, iconeChama);

  pinMode(PINO_LED_OK, OUTPUT);
  pinMode(PINO_LED_AV, OUTPUT);
  pinMode(PINO_LED_AL, OUTPUT);
  pinMode(PINO_BUZZER, OUTPUT);

  lcd.setCursor(0, 0);
  lcd.write(3);
  lcd.print(" FireWatch v1 ");
  lcd.write(3);
  lcd.setCursor(0, 1);
  lcd.print(" Inicializando..");
  delay(2000);
  lcd.clear();

  Serial.println("{\"sistema\": \"FireWatch iniciado\", \"sensor\": \"DHT22+MQ2\", \"output\": \"JSON\"}");
}

// --- Loop ---
void loop() {
  unsigned long agora = millis();
  if (agora - ultimaLeitura >= INTERVALO) {
    ultimaLeitura = agora;

    float temp = 0, umidade = 0;
    lerDHT(temp, umidade);
    int fumaca = lerFumaca();

    if (temp == -1) return;

    contadorLeituras++;
    estadoAtual = avaliarEstado(temp, umidade, fumaca);

    atualizarLEDs(estadoAtual);
    atualizarBuzzer(estadoAtual);
    exibirLCD(temp, umidade, fumaca, estadoAtual);
    exibirSerial(temp, umidade, fumaca, estadoAtual);

    estadoAnterior = estadoAtual;
  }
}
