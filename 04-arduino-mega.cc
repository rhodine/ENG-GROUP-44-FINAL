#include <SPI.h>
#include <LoRa.h>

#define LORA_SS   53
#define LORA_RST   9
#define LORA_DIO0  2

void setup()
{
  Serial.begin(9600);
  Serial1.begin(9600);

  LoRa.setPins(LORA_SS, LORA_RST, LORA_DIO0);

  if (!LoRa.begin(915E6))
  {
    Serial.println("LoRa Init Failed");
    while (1);
  }

  Serial.println("Gateway Ready");
}

void loop()
{
  int packetSize = LoRa.parsePacket();

  if (packetSize)
  {
    String incoming = "";

    while (LoRa.available())
    {
      incoming += (char)LoRa.read();
    }

    Serial.println(incoming);

    // Forward to ESP8266
    Serial1.println(incoming);
  }
}s