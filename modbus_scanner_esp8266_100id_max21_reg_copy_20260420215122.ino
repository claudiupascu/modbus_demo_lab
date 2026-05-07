#include <ESP8266WiFi.h>
#include <ESPAsyncWebServer.h>
#include <ModbusRTU.h>
#include <SoftwareSerial.h>

const char* ssid = "ACGI0";
const char* password = "Zxas0987";

#define RX_PIN 4    // D2
#define TX_PIN 5    // D1
#define DERE_PIN 12 // D6
#define MAX_REGS 20 // Câți regiștri citim de la device-ul găsit

SoftwareSerial S(RX_PIN, TX_PIN);
ModbusRTU mb;
AsyncWebServer server(80);

// Variabile stare scanare
int foundID = -1; 
uint16_t regs[MAX_REGS];
int currentScanningID = 1;
bool isScanning = true;

void setup() {
  Serial.begin(115200);
  S.begin(9600, SWSERIAL_8N1);
  
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  Serial.println("\nIP Server: " + WiFi.localIP().toString());

  mb.begin(&S, DERE_PIN);
  mb.master();

  // Pagina Web
  server.on("/", HTTP_GET, [](AsyncWebServerRequest *request){
    String html = "<html><head><meta charset='UTF-8'><meta http-equiv='refresh' content='3'></head>";
    html += "<body style='font-family:sans-serif; text-align:center; background:#f0f0f0;'>";
    html += "<h1>Modbus Scanner (1-100)</h1>";
    
    if (foundID == -1) {
      html += "<div style='color:orange;'><h2>Se scanează ID: " + String(currentScanningID) + "...</h2></div>";
    } else {
      html += "<div style='background:white; padding:20px; border-radius:10px; display:inline-block; border:2px solid green;'>";
      html += "<h2 style='color:green;'>Dispozitiv Găsit la ID: " + String(foundID) + "</h2><hr>";
      html += "<table border='1' style='margin:auto; border-collapse:collapse;'>";
      for(int i=0; i<MAX_REGS; i++) {
        html += "<tr><td style='padding:5px;'>Registru " + String(i) + "</td>";
        html += "<td style='padding:5px; font-weight:bold;'>" + String(regs[i]) + "</td></tr>";
      }
      html += "</table><br><button onclick=\"location.href='/rescan'\">Scanează din nou</button></div>";
    }
    html += "</body></html>";
    request->send(200, "text/html", html);
  });

  // Resetare scanare
  server.on("/rescan", HTTP_GET, [](AsyncWebServerRequest *request){
    foundID = -1;
    currentScanningID = 1;
    isScanning = true;
    request->redirect("/");
  });

  server.begin();
}

void loop() {
  if (isScanning && !mb.slave()) {
    // Încercăm să citim de la ID-ul curent
    mb.readHreg(currentScanningID, 0, regs, MAX_REGS, [](Modbus::ResultCode event, uint16_t transactionId, void* data) {
      if (event == Modbus::EX_SUCCESS) {
        foundID = transactionId;
        isScanning = false; // Oprim scanarea când găsim primul device
      }
      return true;
    });

    uint32_t wait = millis();
    while(mb.slave() && (millis() - wait < 100)) { // Timeout rapid 100ms
      mb.task();
      yield();
    }

    if (isScanning) {
      currentScanningID++;
      if (currentScanningID > 100) currentScanningID = 1; // Loop 1-100
    }
  }
  delay(50);
}
