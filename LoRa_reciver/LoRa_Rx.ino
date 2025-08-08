
//Libraries for LoRa
#include <SPI.h>
#include <LoRa.h>

//Libraries for OLED Display
#include <Adafruit_SSD1306.h>
#include <Wire.h>
#include <Adafruit_GFX.h>


//define the pins used by the LoRa transceiver module
#define SCK 5
#define MISO 19
#define MOSI 27
#define SS 18
#define RST 14
#define DIO0 26

//433E6 for Asia
//866E6 for Europe
//915E6 for North America
#define BAND 915E6

//OLED pins
#define OLED_SDA 4
#define OLED_SCL 15
#define OLED_RST 16
#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RST);

String LoRaData;

//Variáveis globais
float temp_bmp, pres_bmp, temp_ath, hum_ath;

void setup() {
  //initialize Serial Monitor
  Serial.begin(115200);

  //reset OLED display via software
  pinMode(OLED_RST, OUTPUT);
  digitalWrite(OLED_RST, LOW);
  delay(20);
  digitalWrite(OLED_RST, HIGH);

  //initialize OLED
  Wire.begin(OLED_SDA, OLED_SCL);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3c, false, false)) {  // Address 0x3C for 128x32
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Don't proceed, loop forever
  }

  display.clearDisplay();
  display.setTextColor(WHITE);
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.print("LORA RECEIVER ");
  display.display();

  Serial.println("LoRa Receiver Test");

  //SPI LoRa pins
  SPI.begin(SCK, MISO, MOSI, SS);
  //setup LoRa transceiver module
  LoRa.setPins(SS, RST, DIO0);

  if (!LoRa.begin(BAND)) {
    Serial.println("Starting LoRa failed!");
    while (1)
      ;
  }
  Serial.println("LoRa Initializing OK!");
  display.setCursor(0, 10);
  display.println("LoRa Initializing OK!");
  display.display();
  // Teste
  temp_bmp = 0;
  pres_bmp = 0;
  temp_ath = 0;
  hum_ath = 0;
}

void loop() {

  //try to parse packet
  int packetSize = LoRa.parsePacket();
  if (packetSize) {
    //received a packet
    Serial.print("Received packet ");

    //read packet
    while (LoRa.available()) {
      LoRaData = LoRa.readString();
      sscanf(LoRaData.c_str(), "%f %f %f %f", &temp_bmp, &pres_bmp, &temp_ath, &hum_ath);
      Serial.print(LoRaData);
    }

    //print RSSI of packet
    int rssi = LoRa.packetRssi();
    Serial.print(" with RSSI ");
    Serial.println(rssi);

    // Dsiplay information
    display.clearDisplay();
    display.setCursor(35, 0);
    display.print("LoRa Rx");
    display.setCursor(12, 22);
    display.print("BMP280");
    display.setCursor(76, 22);
    display.print("AHT10");
    display.drawLine(66, 18, 66, 61, 1);
    display.setCursor(12, 36);
    display.print(temp_bmp);
    display.setCursor(12, 48);
    display.print(pres_bmp);
    display.setCursor(76, 36);
    display.print(temp_ath);
    display.setCursor(76, 48);
    display.print(hum_ath);
    display.display();
  }
}

/* Se n der certo
// Encontre os índices dos espaços para saber onde os valores terminam
int firstSpace = LoRaData.indexOf(' ');
int secondSpace = LoRaData.indexOf(' ', firstSpace + 1);
int thirdSpace = LoRaData.indexOf(' ', secondSpace + 1);

// Extraia os valores usando substring e os converta para float
float temp1 = LoRaData.substring(0, firstSpace).toFloat();
float pressao = LoRaData.substring(firstSpace + 1, secondSpace).toFloat();
float temp2 = LoRaData.substring(secondSpace + 1, thirdSpace).toFloat();
float humidade = LoRaData.substring(thirdSpace + 1).toFloat();


*/