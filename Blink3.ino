#include <SoftwareSerial.h>
#include <DFRobotDFPlayerMini.h>

// ---------------- กำหนดขา ----------------
#define SOUND_SENSOR1 A0   // Sound Sensor Module ตัวที่ 1
#define SOUND_SENSOR2 A1   // KY-037
#define SOUND_SENSOR3 A2   // Sound Sensor Module ตัวที่ 2
#define DFPLAYER_RX   11
#define DFPLAYER_TX   10

SoftwareSerial mySoftwareSerial(DFPLAYER_TX, DFPLAYER_RX);
DFRobotDFPlayerMini myDFPlayer;

const int threshold = 700;            // ค่าความดังเกินที่จะเล่นไฟล์
unsigned long lastPlayTime = 0;       // เวลาครั้งล่าสุดที่เล่นไฟล์
const unsigned long playDelay = 20000; // ดีเลย์ 20 วินาที (20000 ms)

void setup() {
  Serial.begin(9600);
  mySoftwareSerial.begin(9600);

  if (!myDFPlayer.begin(mySoftwareSerial)) {
    Serial.println("❌ ไม่พบ DFPlayer Mini! ตรวจสาย TX/RX, SD Card");
    while (true);
  }
  myDFPlayer.volume(25);  // ปรับเสียง 0-30
}

void loop() {
  int sensor1 = analogRead(SOUND_SENSOR1);  
  int sensor2 = analogRead(SOUND_SENSOR2);  
  int sensor3 = analogRead(SOUND_SENSOR3);  

  Serial.print("Mic1: ");
  Serial.print(sensor1);
  Serial.print(" | Mic2: ");
  Serial.print(sensor2);
  Serial.print(" | Mic3: ");
  Serial.println(sensor3);

  unsigned long currentTime = millis();

  // ถ้าเสียงจากไมค์ใด ๆ ดังเกิน threshold และผ่านไปแล้ว 20 วินาที
  if ((sensor1 > threshold || sensor2 > threshold || sensor3 > threshold) 
      && (currentTime - lastPlayTime >= playDelay)) {
    myDFPlayer.play(1);          // เล่นไฟล์เดียวกัน (0001.mp3)
    lastPlayTime = currentTime;  // อัปเดตเวลา
  }

  // loop ทำงานต่อเนื่อง
}
