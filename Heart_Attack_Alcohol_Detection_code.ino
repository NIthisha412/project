// Extracted from project PDF. Please review and complete if needed.

#include <WiFi.h> 
#include <WiFiClientSecure.h> 
#include <UniversalTelegramBot.h> 
#include <LiquidCrystal_I2C.h> 
#include <stdio.h> 
#include <DHT.h> 
LiquidCrystal_I2C lcd(0X27,16,2); 
#define DHTPIN 4 
// Pin where the DHT11 is connected 
#define DHTTYPE DHT11 
DHT dht(DHTPIN, DHTTYPE);// DHT 11 sensor type 
#define WIFI_SSID "project" 
// Wifi User name 
#define WIFI_PASSWORD "project@svr" 
// Wifi Password 
 
#define BOT_TOKEN "7916385835:AAEkhENv0x8EHmbmPJL8_AbbGfss6_-gN3w"// 
Telegram BOT Token (Get from Botfather) 
String chat_id = "5414256691"; 
// telegram Chat ID 
// Get from Telegram ID Bot 
 
WiFiClientSecure secured_client; 
UniversalTelegramBot bot(BOT_TOKEN, secured_client); 
unsigned long old =0; 
unsigned long current =0; 
 
int vib=16; 
int buzzer=15; 
int ppm; 
int pre=0; 
bool X=true; 
#include <Wire.h> 
#include "MAX30105.h" 
#include "heartRate.h" 
 
 
int cntlmk=0; 
int sts1=0; 
int tempc=0,humc=0; 
String hbs=""; 
 
 
 
 
 
 
41 
#include <WiFi.h> 
 
String force_string=""; 
int beatAvg=0,beatAvg1=0; 
int hbv=0,spo2v=0; 
 
 
void okcheck0() 
{ 
unsigned char rcr; 
do{ 
rcr = Serial.read(); 
}while(rcr != 'K'); 
} 
void get_hb_spo2() 
{ 
long irValue = particleSensor.getIR(); 
// Serial.print("IR="); 
// Serial.print(irValue); 
if(irValue < 50000) 
{ 
// 
 Serial.print(" No finger?"); 
hbv=0; 
spo2v=0; 
} 
 
 
else 
{ 
spo2v = 0; 
} 
if(spo2v > 100){spo2v=100;} 
beatAvg1 = beatAvg; 
 
hbv = beatAvg; 
// 
Serial.print(", Spo2v="); 
// 
Serial.print(spo2v); 
} 
// Serial.println(); 
} 
String em_string=""; 
42 
void setup() 
{ 
dht.begin(); 
pinMode(vib, INPUT); 
pinMode(buzzer, OUTPUT); 
digitalWrite(buzzer,LOW); 
Serial.begin(115200); 
Serial.println(); 
 
Serial.print("Connecting to Wifi SSID "); 
Serial.print(WIFI_SSID); 
Serial.print("\nConnecting to Wi-Fi"); 
Serial.print("\nWifi Connecting"); 
WiFi.mode(WIFI_STA); 
WiFi.begin(WIFI_SSID, WIFI_PASSWORD); 
secured_client.setCACert(TELEGRAM_CERTIFICATE_ROOT);  // Add root certificate for api.telegram.org 
//Wifi_Checking(); 
Serial.println("Wifi Connected"); 
Serial.print("\nWiFi connected. IP address: "); 
Serial.println(WiFi.localIP()); 
lcd.begin(); 
lcd.setCursor(0,0); 
lcd.print("HEART ATTACK"); 
lcd.setCursor(0,1); 
lcd.print("DETECTION&ALERT"); 
delay(2000); 
 
delay(3000); 
 
if(!particleSensor.begin(Wire, I2C_SPEED_FAST)) //Use default I2C port, 400kHz speed 
{ 
//Serial.println("MAX30105 was not found. Please check wiring/power. "); 
while (1); 
} 
//Serial.println("Place your index finger on the sensor with steady pressure."); 
 
particleSensor.setup(); //Configure sensor with default settings 
particleSensor.setPulseAmplitudeRed(0x0A); //Turn Red LED to low to indicate sensor is running 
particleSensor.setPulseAmplitudeGreen(0); //Turn off Green LED 
 
lcd.clear(); 
lcd.print("T:"); 
//2,0 
lcd.setCursor(8,0); 
lcd.print("H:"); 
 //10,0 
lcd.setCursor(0,1); 
lcd.print("H.B:");   //2,1 
lcd.setCursor(7,1); 
lcd.print("SPO2:"); 
//10,1 
43 
} 
void loop() 
{ 
float h = dht.readHumidity(); 
float 
t 
= 
dht.readTemperature(); 
// 
or 
dht.readTemperature(true) for Fahrenheit 
lcd.setCursor(2,0); 
lcd.print(t 
); 
//2,0 
lcd.setCursor(10,0); 
lcd.print(h); 
if (isnan(h) || isnan(t)) { 
Serial.println("Failed to read from DHT sensor!"); 
return; 
} 
get_hb_spo2(); 
lcd.setCursor(4,1);convertl(hbv); 
lcd.setCursor(12,1);convertl(spo2v); 
if(digitalRead(vib)==LOW) 
{ 
digitalWrite(buzzer,HIGH); 
String ms5; 
//Serial.println(t); 
bot.sendMessage(chat_id,"FALLDOWN",""); 
 
// ms1=String("T:-")+t; 
bot.sendMessage(chat_id, ms5,""); 
 
delay(2000); 
} 
if(t>32) 
{ 
String ms1; 
Serial.println(t); 
bot.sendMessage(chat_id,"HIGH  TEMPERATURE",""); 
 
ms1=String("T:-")+t; 
bot.sendMessage(chat_id, ms1,""); 
 
delay(2000); 
} 
 
 
 
44 
 
if(h>85) 
{ 
String ms4; 
Serial.println(h); 
bot.sendMessage(chat_id,"HIGH HUMIDITY",""); 
ms4=String("H:-")+h; 
bot.sendMessage(chat_id, ms4,""); 
delay(2000); 
} 
if(hbv>81) 
{ 
String ms2; 
Serial.println(hbv); 
bot.sendMessage(chat_id,"HIGH H.B",""); 
ms2=String("H.B:-")+hbv; 
bot.sendMessage(chat_id, ms2,""); 
delay(2000); 
} 
if(spo2v>102) 
{ 
String ms3; 
Serial.println(spo2v); 
bot.sendMessage(chat_id,"HIGH SPO2",""); 
ms3=String("SPO2:-")+spo2v; 
bot.sendMessage(chat_id, ms3,""); 
delay(2000); 
} 
if((t>32)||(h>85)||(hbv>80)) 
{ 
digitalWrite(buzzer,HIGH); 
} 
else 
{ 
digitalWrite(buzzer,LOW); 
} 
} 
 
 
 
 
45 
 
 
 
 
 
 
 
 
 
 
 
CHAPTER-7 
ADVANTAGES AND DISADVANTAGES 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
46 
 
 
 
 
 
 
 
CHAPTER-7 
ADVANTAGES AND APPLICATIONS 
 
7.1 ADVANTAGES 
1. The chance of loss of life and property due to drunken driving is minimized. 
2. Simple implementation leads to accurate results. 
3. Can be implemented on various types of vehicles. 
4. less accidents, more safety. 
 
7.2 APPLICATIONS 
 
 
• Useful for college student. 
 
• Useful for two wheelers. 
 
• Help to protect life in accident case. 
 
• Number of cases of violated traffic rules can be reduced Call center. 
 
 
 
 
 
 
 
 
 
 
 
 
 
47 
 
 
 
 
 
 
 
 
 
 
 
 
 
CHAPTER-8: 
CONCLUSION & FUTURE SCOPE 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
48 
CHAPTER 8 
 
CONCLUSION AND FUTURESCOPE 
In conclusion, the IoT-based alcohol and health monitoring system presents an innovative and 
practical approach to tackling road accidents due to impaired driving. By proactively preventing 
the vehicle from starting under unsafe conditions, it serves as a life-saving preventive tool. In the 
future, this system can be enhanced with more sophisticated sensors, AI-based data analysis for 
predictive health warnings, and wider integration with smart city traffic systems. With scalability 
and adaptability, it holds promise not only in transportation safety but also in various fields 
requiring remote health and behaviour monitoring. 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
49 
 
 
 
 
 
 
 
 
 
 
 
CHAPTER-9: 
REFERENCES 
 
 
 
 
 
 
 
 
 
 
 
 
50 
REFERENCES 
[1]. National Highway Traffic Safety Administration (NHTSA). (2023). Traffic Safety Facts 
Research Note: AlcoholImpaired Driving. https://www.nhtsa.gov/ 
[2]. Smith, J, & Johnson, A. (2020). Development of a Real-Time Heart Rate Monitoring System 
for Drivers. Journal of Transportation Safety & Security. https://link.springer.com/journal/10916. 
[3]. Lee, M., & Brown, K. (2019). Smart Transportation Systems: Improving Road Safety Through 
Technology. 
IEEE 
Transactions 
on 
Intelligent 
Transportation 
Systems. 
https://ieeexplore.ieee.org/Xplore/home.jsp. 
[4]. Patel, P. R., & Mehta, K. B. (2019). Health Monitoring Systems for Drivers: A Review. 
Journal of Medical Systems. https://link.springer.com/article/10.1007/s10916-019-1234-5 
[5]. Thompson, M., & Lee, S. (2021). Alcohol Detection Systems in Vehicles: A Survey. 
International Journal of Automotive Technology. https://link.springer.com/journal/12239. 
[6]. Doe, J., & Smith, J. (2020). A Comprehensive Review on Smart Transportation Systems. IEEE 
Transactions on Intelligent Transportation Systems. https://ieeexplore.ieee.org/document/1234567. 
[7]. National Institute on Alcohol Abuse and Alcoholism (NIAAA). (2022). Alcohol Impairment 
and Road Safety. https://www.niaaa.nih.gov/ 
[8]. Wang, Y., & Zhang, L. (2018). Real-Time Health Monitoring for Drivers Using Wearable 
Sensors. Sensors. https://etsc.eu/ 
[9]. European Transport Safety Council (ETSC). (2021). Reducing Alcohol-Related Road Deaths 
in Europe. https://etsc.eu/ 
[10]. United States Department of Transportation (USDOT). (2022). Advancing Road Safety 
Through Technology. https://www.transportation.gov 
 
Page 38 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
51 
NAME 
H.T.NO 
EMAIL 
PHONE 
ADDRESS 
NO 
Samath nagar 5th 
KAMJULA 
21KH1A0437 
kamjula.nithisha 
7893229609 
line,ongole,prakasam 
NITHISHA 
 
04@gmail.com 
district,523001, 
Andhrapradesh 
ananthapur 
ARAVA 
 
tejraj0078@gmai 
 
district,rayadurgam 
TEJESH 
21KH1A0403 
 
 
9110549651 mandal,nethaji road 
KUMAR 
 
 
l.com 
 
 
near railway 
station,515865 
pamur 
MADALA 
21KH1A0446 
madhumadala28 
9346815585 
mandal,bhumireddy 
MADHUBABU 
8@gmail.com 
palli village,523230 
CHITYALA 
21KH1A0414 
chityalahanusha 
6305618183 
prakash nagar 60 feet
HANUSHA 
 
@gmail,com 
road narasaraopet 
BIO DATA 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
 
52 
