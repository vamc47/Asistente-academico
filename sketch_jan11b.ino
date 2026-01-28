#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Keypad.h>
#include <WiFi.h>
#include <WebServer.h>
#include <ArduinoJson.h>
#include <HTTPClient.h>
#define BTN_LCD 4

enum Pantalla {
  MENU,
  LISTA,
  DETALLE
};

Pantalla pantallaActual = MENU;

// LCD I2C
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Servidor web
WebServer server(80);

// Estado pantalla
bool pantallaEncendida = false;
bool accionPendiente = false;
int accionIndex = -1;

// WiFi
const char* ssid = "TP-Link_59C2";
const char* password = "88554532";

// Datos
String listaTareas[50];
int tareasRemotas = 0;
int tareaActual = 0;

// Prototipos
void mostrarMenu();
void mostrarLista();
void handleEstado();
void notificarBorrado();

// ---------- KEYPAD ----------
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1','2','3','A'},
  {'4','5','6','B'},
  {'7','8','9','C'},
  {'*','0','#','D'}
};

byte rowPins[ROWS] = {13, 12, 14, 27};
byte colPins[COLS] = {26, 25, 33, 32};

Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

// ---------- ESTADOS ----------
void handleEstado() {
  pantallaActual = MENU;
  if (!server.hasArg("plain")) {
    server.send(400, "text/plain", "Sin body");
    return;
  }

  StaticJsonDocument<1024> doc;
  DeserializationError error = deserializeJson(doc, server.arg("plain"));

  if (error) {
    server.send(400, "text/plain", "JSON invalido");
    return;
  }

  JsonArray tareas = doc["tareas"].as<JsonArray>();

  int i = 0;
  for (JsonVariant v : tareas) {
    if (i < 50) {
      listaTareas[i] = v.as<String>();
      i++;
    }
  }

  tareasRemotas = i;
  tareaActual = 0;

  mostrarMenu();
  server.send(200, "text/plain", "OK");
}








// ---------- SETUP ----------
void setup() {
  Serial.begin(115200);

  Wire.begin(21, 22);

  pinMode(BTN_LCD, INPUT_PULLUP);

  lcd.begin();
  lcd.backlight();

  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  Serial.print("ESP32 IP: ");
  Serial.println(WiFi.localIP());

  // ---- ENDPOINTS ----
  server.on("/estado", HTTP_POST, handleEstado);

  server.on("/accion", HTTP_GET, []() {
    if (accionPendiente) {
      StaticJsonDocument<200> doc;
      doc["accion"] = "borrar";
      doc["index"] = accionIndex;

      accionPendiente = false;
      accionIndex = -1;

      String out;
      serializeJson(doc, out);
      server.send(200, "application/json", out);
    } else {
      server.send(200, "application/json", "{\"accion\":\"ninguna\"}");
    }
  });

  server.begin();
}




// ---------- LOOP ----------
void loop() {
  /* --- SERVIDOR HTTP --- */
  server.handleClient();

  /* --- BOTÓN DE PANTALLA (SIEMPRE) --- */
    static bool lastBtnState = HIGH;
  static unsigned long lastDebounceTime = 0;
  const unsigned long debounceDelay = 200;
  
  bool btnState = digitalRead(BTN_LCD);
  
  if (lastBtnState == HIGH && btnState == LOW) {
    unsigned long now = millis();
  
    if (now - lastDebounceTime > debounceDelay) {
      pantallaEncendida = !pantallaEncendida;
  
      if (pantallaEncendida) {
        lcd.backlight();
        mostrarMenu();
      } else {
        lcd.noBacklight();
      }
  
      lastDebounceTime = now;
    }
  }
  
  lastBtnState = btnState;


  /* --- KEYPAD (SOLO SI HAY TECLA) --- */
  char key = keypad.getKey();
  if (!key) return;
  
  if (accionPendiente) {
  return;
}


  /* --- HOME GLOBAL --- */
  if (key == '*') {
    pantallaActual = MENU;
    mostrarMenu();
    return;
  }

  /* ----- MENU ----- */
  if (pantallaActual == MENU) {
    if (key == '5' && tareasRemotas > 0) {
      pantallaActual = LISTA;
      mostrarLista();
    }
  }

  /* ----- LISTA ----- */
  else if (pantallaActual == LISTA && tareasRemotas > 0) {

    // avanzar
    if (key == '2') {
      tareaActual = (tareaActual + 1) % tareasRemotas;
      mostrarLista();
    }

    // retroceder
    if (key == '8') {
      tareaActual = (tareaActual - 1 + tareasRemotas) % tareasRemotas;
      mostrarLista();
    }

    // SOLO el * vuelve al menu
    if (key == '*') {
      pantallaActual = MENU;
      mostrarMenu();
    }
    // borrar (marcar como hecha)
    if (key == '7') {
    accionPendiente = true;
    accionIndex = tareaActual;
  
    pantallaActual = MENU;   // 
  
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Marcada local");
    lcd.setCursor(0,1);
    lcd.print("Esperando...");
  
    return;
  }
  char key = keypad.getKey();
if (!key) return;

Serial.print("Tecla detectada: ");
Serial.println(key);





  }
}

 





// ---------- PANTALLAS ----------
void mostrarMenu() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("UNIVERSIDAD");

  lcd.setCursor(0, 1);
  if (tareasRemotas == 0) {
    lcd.print("Todo al dia");
  } else {
    lcd.print("Tareas: ");
    lcd.print(tareasRemotas);
  }
}


void mostrarLista() {
  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print("Pendiente ");
  lcd.print(tareaActual + 1);
  lcd.print("/");
  lcd.print(tareasRemotas);

  lcd.setCursor(0, 1);
  lcd.print(listaTareas[tareaActual]);
}
