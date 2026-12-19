#include <SPI.h>
#include <Ethernet.h>
#include <EthernetUdp.h>
#include <Wire.h> 
#include <LiquidCrystal_I2C.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);

byte mac[] = { 0xDE, 0xAD, 0xBE, 0xEF, 0xFE, 0xED };
IPAddress ip(192, 168, 1, 177); 
unsigned int localPort = 8888;  

const int dnsLed = 8;     
const int webLed = 9;     
const int buzzerPin = 5;  
const int speedLeds[] = {2, 3, 4, 6, 7}; 

EthernetUDP Udp;
char packetBuffer[UDP_TX_PACKET_MAX_SIZE]; 
unsigned long lastPacketTime = 0;
int currentPPS = 0;

void setup() {
  lcd.init();
  lcd.backlight();
  pinMode(dnsLed, OUTPUT);
  pinMode(webLed, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  for(int i=0; i<5; i++) pinMode(speedLeds[i], OUTPUT);
  
  lcd.setCursor(0, 0);
  lcd.print("SYSTEM STARTING");
  lcd.setCursor(0, 1);
  lcd.print("TESTING HW...");
  
  digitalWrite(dnsLed, HIGH);
  digitalWrite(webLed, HIGH);
  for(int i=0; i<5; i++) digitalWrite(speedLeds[i], HIGH);
  tone(buzzerPin, 1000, 500); 
  delay(800);
  
  digitalWrite(dnsLed, LOW);
  digitalWrite(webLed, LOW);
  for(int i=0; i<5; i++) digitalWrite(speedLeds[i], LOW);
  
  Ethernet.begin(mac, ip);
  Udp.begin(localPort);
  lastPacketTime = millis();
  
  lcd.clear();
  lcd.print("IP: 192.168.1.177");
  lcd.setCursor(0, 1);
  lcd.print("READY TO SNIFF");
}

void loop() {
  int packetSize = Udp.parsePacket();
  
  if (packetSize) {
    lastPacketTime = millis(); 
    Udp.read(packetBuffer, UDP_TX_PACKET_MAX_SIZE);
    char command = packetBuffer[0];
    
    if (command == 'D') {
      lcd.setCursor(0, 1);
      lcd.print("Last: DNS Query ");
      digitalWrite(dnsLed, HIGH);
      tone(buzzerPin, 2000, 30); 
      delay(30);
      digitalWrite(dnsLed, LOW);
    } 
    else if (command == 'H') {
      lcd.setCursor(0, 1);
      lcd.print("Last: HTTP/Web  ");
      digitalWrite(webLed, HIGH);
      tone(buzzerPin, 800, 30); 
      delay(30);
      digitalWrite(webLed, LOW);
    }
    else if (command == 'S') {
      String data = String(packetBuffer);
      int level = data.substring(1, 2).toInt();
      String ppsVal = data.substring(3);
      
      lcd.setCursor(0, 0);
      lcd.print("PPS: " + ppsVal + "   ");
      
      for(int i=0; i<5; i++) {
        if (i < level) digitalWrite(speedLeds[i], HIGH);
        else digitalWrite(speedLeds[i], LOW);
      }
    }
  }
  
  if (millis() - lastPacketTime > 4000) {
    lcd.setCursor(0, 0);
    lcd.print("STATUS: OFFLINE ");
    lcd.setCursor(0, 1);
    lcd.print("CHECK CONNECTION");
    digitalWrite(speedLeds[2], HIGH); 
    tone(buzzerPin, 400, 100);
    delay(200);
    digitalWrite(speedLeds[2], LOW);
    delay(200);
  }
}