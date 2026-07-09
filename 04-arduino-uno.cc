#include <SPI.h>
#include <LoRa.h>

#define FLAME_SENSOR 7

// ACS712 Inputs
#define CURRENT_A A0
#define CURRENT_B A1
#define CURRENT_C A2

// Voltage Inputs
#define VOLTAGE_A A3
#define VOLTAGE_B A4
#define VOLTAGE_C A5

// LoRa Pins
#define LORA_SS 10
#define LORA_RST 9
#define LORA_DIO0 2

float latitude = 0.32;
float longitude = 32.6;

float currentThreshold = 0.5;

void setup()
{
  Serial.begin(9600);

  pinMode(FLAME_SENSOR, INPUT);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(915E6))
  {
    Serial.println("LoRa Failed");
    while (1);
  }

  Serial.println("LoRa Ready");
}

float readCurrent(int pin)
{
  int adc = analogRead(pin);

  float voltage = adc * (5.0 / 1023.0);

  float current = (voltage - 2.5) / 0.066;

  if(current < 0)
    current = -current;

  return current;
}

float readVoltage(int pin)
{
  int adc = analogRead(pin);

  float voltage = adc * (5.0 / 1023.0);

  voltage *= 5.0;

  return voltage;
}

String detectFault(
      float IA,
      float IB,
      float IC,
      float VA,
      float VB,
      float VC,
      bool fire)
{
  if(fire)
  {
    return "FIRE";
  }

  if(IA < 0.05)
  {
    return "OPEN_A";
  }

  if(IB < 0.05)
  {
    return "OPEN_B";
  }

  if(IC < 0.05)
  {
    return "OPEN_C";
  }

  if(IA > currentThreshold)
  {
    return "LG_A";
  }

  if(IB > currentThreshold)
  {
    return "LG_B";
  }

  if(IC > currentThreshold)
  {
    return "LG_C";
  }

  if(IA > currentThreshold && IB > currentThreshold)
  {
    return "LL_AB";
  }

  if(IB > currentThreshold && IC > currentThreshold)
  {
    return "LL_BC";
  }

  if(IA > currentThreshold && IC > currentThreshold)
  {
    return "LL_AC";
  }

  return "NORMAL";
}

void loop()
{
  float IA = readCurrent(CURRENT_A);
  float IB = readCurrent(CURRENT_B);
  float IC = readCurrent(CURRENT_C);

  float VA = readVoltage(VOLTAGE_A);
  float VB = readVoltage(VOLTAGE_B);
  float VC = readVoltage(VOLTAGE_C);

  bool fire = digitalRead(FLAME_SENSOR) == LOW;

  String fault =
      detectFault(
      IA, IB, IC,
      VA, VB, VC,
      fire);

  String packet =
      String packet =
      String(IA,2)+","+
      String(IB,2)+","+
      String(IC,2)+","+
      String(VA,2)+","+
      String(VB,2)+","+
      String(VC,2)+","+
      String(fire)+","+
      fault+","+
      String(latitude,2)+","+
      String(longitude,2);

  LoRa.beginPacket();
  LoRa.print(packet);
  LoRa.endPacket();

  Serial.println(packet);

  delay(3000);
}