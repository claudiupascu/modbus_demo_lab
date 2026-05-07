#include <ModbusRTUSlave.h>

// Configurare MAX485
#define DE_RE_PIN 2
// Serial Software (optional, altfel folositi Serial Hardware)
#include <SoftwareSerial.h>
SoftwareSerial RS485Serial(11, 10); // RX, TX

// Configurare Modbus
const byte SLAVE_ID = 1; // Adresa Modbus
uint16_t holdingRegisters[20]; // Zona de stocare registri

ModbusRTUSlave slave(RS485Serial, DE_RE_PIN);

void setup() {
  RS485Serial.begin(9600); // PAC4200 default baud rate
  slave.begin(SLAVE_ID, 9600);
  
  // Mapare registri (Holding Registers)
  slave.configureHoldingRegisters(holdingRegisters, 20);
}

void loop() {
  // Simulare date PAC4200 (valori fictive)
  // Tensiune Ua-n (registrul 1,3,5) - ex: 230.5V, scalat la 2305
  holdingRegisters[1] = 2305; 
  holdingRegisters[3] = 2311;
  holdingRegisters[5] = 2337;
  // Tesnsiuni intre faze (registrul 7,9,11) - ex: 411.8V, scalat la 4118
  holdingRegisters[7] = 4118; 
  holdingRegisters[9] = 4031;
  holdingRegisters[11] =4088;
  // Curenti pe faze (registrul 13,15,17) - ex: 10A
  holdingRegisters[13] = 100;
  holdingRegisters[15] = 107;
  holdingRegisters[17] = 102;
  // Putere faza 1 (registrul 19) - ex: 2108W
  holdingRegisters[19] = 2108;
  // Procesare cereri Modbus
  slave.poll();
}

