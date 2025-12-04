#define BLYNK_TEMPLATE_ID "TMPL3oRewC9iS"
#define BLYNK_TEMPLATE_NAME "Cattle Health Monitoring"
#define BLYNK_AUTH_TOKEN "q7njyubzt5P0dHrDtW7o-LCntQp2aDcr"
#define BLYNK_PRINT Serial

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>
#include <SoftwareSerial.h>

SoftwareSerial arduino(13, 15);
BlynkTimer timer;

const char* ssid = "Gilta";
const char* password = "gilta2818";

int temp, stat, pulse;

void setup()
{
  Serial.begin(9600);
  arduino.begin(9600);

  Serial.print("Connecting to WiFi: ");
  Serial.println(ssid);

  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, password);

  Serial.print("Connecting....");

  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.print(".");
  }

  Serial.println();
  Serial.print("Connected to WiFi network with IP Address: ");
  Serial.println(WiFi.localIP());

  timer.setInterval(1000L, myTimer);
}

void loop()
{
  Blynk.run();
  timer.run();  // This is important for BlynkTimer to work properly
}

void myTimer() {
  if (arduino.available() > 0) {
    char inputString[100];
    arduino.readBytesUntil('\n', inputString, sizeof(inputString));

    char *token = strtok(inputString, " \n");

    if (token != NULL) {
      temp = atoi(token);
      token = strtok(NULL, " \n");
    }

    if (token != NULL) {
      stat = atoi(token);
      token = strtok(NULL, " \n");
    }
    if (token != NULL) {
      pulse = atoi(token);
    }

    Serial.print("Temp: ");
    Serial.println(temp);
    Serial.print("Stat: ");
    Serial.println(stat);
    Serial.print("Pulse: ");
    Serial.println(pulse);

    Blynk.virtualWrite(V0, temp);  
    Blynk.virtualWrite(V1, stat);
    Blynk.virtualWrite(V2, pulse);
    if (temp>40 && stat && pulse>85)  Blynk.logEvent("abnormal","Abnormality detected!");  
  }
}