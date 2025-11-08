#include <WiFi.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <time.h>

// =======================
// CONFIGURAÇÕES DO WIFI
// =======================
const char* ssid = "VITOR 203 - 2.4G (FLASHNET)";
const char* password = "49414941";

// =======================
// CONFIGURAÇÃO DO LCD
// =======================
LiquidCrystal_I2C lcd(0x27, 16, 2);

// =======================
// FUSO HORÁRIO DO BRASIL (UTC-3)
// =======================
// Usamos o formato POSIX para definir o timezone.
// “<-03>3” = UTC-3, sem horário de verão.
// Para horário de verão automático, seria algo como:
// "BRT3BRST,M10.3.0/0,M2.3.0/0"
const char* TZ_INFO = "BRT3";  // Fuso horário fixo UTC-3

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22);
  lcd.init();
  lcd.backlight();
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Conectando WiFi");

  WiFi.begin(ssid, password);
  int tentativas = 0;
  while (WiFi.status() != WL_CONNECTED && tentativas < 30) {
    delay(500);
    lcd.print(".");
    tentativas++;
  }

  lcd.clear();
  if (WiFi.status() == WL_CONNECTED) {
    lcd.print("WiFi conectado!");
    Serial.println("WiFi conectado!");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
  } else {
    lcd.print("Falha WiFi");
    Serial.println("Falha na conexao WiFi.");
  }

  delay(1000);
  lcd.clear();

  // ============================
  // SINCRONIZAÇÃO NTP AUTOMÁTICA
  // ============================
  configTime(0, 0, "pool.ntp.org", "time.nist.gov");
  setenv("TZ", TZ_INFO, 1);
  tzset();

  lcd.setCursor(0, 0);
  lcd.print("Sincronizando...");
  Serial.println("Sincronizando hora via NTP...");

  struct tm timeinfo;
  while (!getLocalTime(&timeinfo)) {
    delay(500);
    Serial.print(".");
  }

  lcd.clear();
  lcd.print("Relogio pronto!");
  delay(1000);
  lcd.clear();
}

void loop() {
  struct tm timeinfo;
  if (!getLocalTime(&timeinfo)) {
    lcd.setCursor(0, 0);
    lcd.print("Erro no tempo!");
    delay(1000);
    return;
  }

  // ============================
  // FORMATANDO HORA E DATA
  // ============================
  char hora[9];   // HH:MM:SS
  char data[17];  // DD/MM/YYYY Dia

  strftime(hora, sizeof(hora), "%H:%M:%S", &timeinfo);
  strftime(data, sizeof(data), "%d/%m/%Y %a", &timeinfo);

  // Exibe no LCD
  lcd.setCursor(0, 0);
  lcd.print("                ");
  lcd.setCursor(0, 0);
  lcd.print(hora);

  lcd.setCursor(0, 1);
  lcd.print("                ");
  lcd.setCursor(0, 1);
  lcd.print(data);

  // Mostra também no Serial (UTF-8)
  Serial.print("Hora: ");
  Serial.print(hora);
  Serial.print(" | Data: ");
  Serial.println(data);

  delay(1000); // Atualiza a cada 1 segundo
}
