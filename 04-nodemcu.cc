#define BLYNK_TEMPLATE_ID "TEMPLATE_ID"
#define BLYNK_TEMPLATE_NAME "TEMPLATE_NAME" "
#define BLYNK_AUTH_TOKEN "AUTH_TOKEN"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

char auth[] = BLYNK_AUTH_TOKEN;

const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";

String apiKey = "YOUR_THINGSPEAK_API_KEY";

WiFiClient client;

void setup()
{
  Serial.begin(9600);

  WiFi.begin(ssid,password);

  while(WiFi.status()!=WL_CONNECTED)
  {
    delay(500);
  }

  Blynk.begin(auth,ssid,password);
}

void sendToThingSpeak(
float IA,float IB,float IC,
float VA,float VB,float VC,
String fire,String fault)
{
  if(client.connect("api.thingspeak.com",80))
  {
    String url =
    "/update?api_key=" + apiKey +
    "&field1=" + String(IA) +
    "&field2=" + String(IB) +
    "&field3=" + String(IC) +
    "&field4=" + String(VA) +
    "&field5=" + String(VB) +
    "&field6=" + String(VC) +
    "&field7=" + fire +
    "&field8=" + fault;

    client.print(String("GET ") + url +
                 " HTTP/1.1\r\n" +
                 "Host: api.thingspeak.com\r\n" +
                 "Connection: close\r\n\r\n");
  }
}

void loop()
{
  Blynk.run();

  if(Serial.available())
  {
    String packet =
      Serial.readStringUntil('\n');

    packet.trim();

   int p1 = packet.indexOf(',');

  int p2 = packet.indexOf(',',p1+1);

  int p3 = packet.indexOf(',',p2+1);

  int p4 = packet.indexOf(',',p3+1);

  int p5 = packet.indexOf(',',p4+1);

  int p6 = packet.indexOf(',',p5+1);

  int p7 = packet.indexOf(',',p6+1);

  int p8 = packet.indexOf(',',p7+1);

  int p9 = packet.indexOf(',',p8+1);

    float IA = packet.substring(0,p1).toFloat();

    float IB = packet.substring(p1+1,p2).toFloat();

    float IC = packet.substring(p2+1,p3).toFloat();

    float VA = packet.substring(p3+1,p4).toFloat();

    float VB = packet.substring(p4+1,p5).toFloat();

    float VC = packet.substring(p5+1,p6).toFloat();

String fire =
packet.substring(p6+1,p7);

String fault =
packet.substring(p7+1,p8);

float latitude =
packet.substring(p8+1,p9).toFloat();

float longitude =
packet.substring(p9+1).toFloat();

    String fire =
      packet.substring(p6+1,p7);

    String fault =
      packet.substring(p7+1);

    Blynk.virtualWrite(V0,IA);
    Blynk.virtualWrite(V1,IB);
    Blynk.virtualWrite(V2,IC);

    Blynk.virtualWrite(V3,VA);
    Blynk.virtualWrite(V4,VB);
    Blynk.virtualWrite(V5,VC);

    Blynk.virtualWrite(V6,fire);
    Blynk.virtualWrite(V7,fault);
    Blynk.virtualWrite(V8,latitude);
    Blynk.virtualWrite(V9,longitude);

    sendToThingSpeak(
      IA,IB,IC,
      VA,VB,VC,
      fire,fault);

    if(fault != "NORMAL")
    {
      Blynk.logEvent(
      "fault_alert",
      fault);
    }

    if(fire == "1")
    {
      Blynk.logEvent(
      "fire_alert",
      "Fire detected");
    }
  }
}