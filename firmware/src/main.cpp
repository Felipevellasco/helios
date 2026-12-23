#include <Arduino.h>
#include <stdint.h>
#include <ModbusMaster.h>

constexpr uint8_t RXD2 = 16;
constexpr uint8_t TXD2 = 17;
constexpr uint8_t tracer_ID = 1;

ModbusMaster tracer;

void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("Iniciando teste do tracer Tracer via Modbus...");

  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  tracer.begin(tracer_ID, Serial2);
}

void loop() {
  uint8_t result = tracer.readInputRegisters(0x3100, 8);

  if (result != tracer.ku8MBSuccess) {
    Serial.printf("Erro de leitura do Modbus: 0x%02X\n", result);

    // Erros comuns:
    // 0xE0 = Invalid Slave ID
    // 0xE2 = Response Timeout
    // 0xE3 = Invalid CRC

    delay(500);
    return;
  }

  float pvVoltage = tracer.getResponseBuffer(0) / 100.0f; // 0x3100
  float pvCurrent = tracer.getResponseBuffer(1) / 100.0f; // 0x3101
  uint32_t pvPowerRaw = (static_cast<uint32_t>(tracer.getResponseBuffer(3)) << 16) |
                        tracer.getResponseBuffer(2); // 0x3102 (Low) & 0x3103 (High)
  float pvPower = pvPowerRaw / 100.0f;

  float battVoltage = tracer.getResponseBuffer(4) / 100.0f; // 0x3104
  float battCurrent = tracer.getResponseBuffer(5) / 100.0f; // 0x3105
  uint32_t battPowerRaw = (static_cast<uint32_t>(tracer.getResponseBuffer(7)) << 16) |
                          tracer.getResponseBuffer(6); // 0x3106 (Low) & 0x3107 (High)
  float battPower = battPowerRaw / 100.0f;

  Serial.println("----------------------------------------\nPainél Solar:");
  Serial.printf("\tTensão: %.2f (Volts)\n", pvVoltage);
  Serial.printf("\tCorrente: %.2f (Amperes)\n", pvCurrent);
  Serial.printf("\tPotência: %.2f (Watts)\n", pvPower);
  Serial.println("Baterias:");
  Serial.printf("\tTensão: %.2f (Volts)\n", battVoltage);
  Serial.printf("\tCorrente: %.2f (Amperes)\n", battCurrent);
  Serial.printf("\tPotência: %.2f (Watts)\n", battPower);
  delay(1000);
}
