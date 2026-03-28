#include <Servo.h>

// กำหนดขาเชื่อมต่ออุปกรณ์
#define TRIGGER_PIN 12    // ขา Trigger ของ Ultrasonic
#define ECHO_PIN 13       // ขา Echo ของ Ultrasonic
#define BUZZER_PIN 3      // ขาบวกของ Passive Buzzer
#define SERVO_PIN 9       // ขาสัญญาณของ Servo Motor

Servo doorServo;          // สร้างอ็อบเจกต์สำหรับควบคุม Servo

// ฟังก์ชันสร้างเสียง "ดิ้งด่อง" [00:17:39]
void dingdong() {
  tone(BUZZER_PIN, 523);  // เสียง "ดิ้ง" (ความถี่ 523Hz)
  delay(300);             // ดังค้างไว้ 0.3 วินาที
  
  tone(BUZZER_PIN, 659);  // เสียง "ด่อง" (ความถี่ 659Hz)
  delay(300);             // ดังค้างไว้ 0.3 วินาที
  
  noTone(BUZZER_PIN);     // ปิดเสียง
}

void setup() {
  // ตั้งค่าโหมดของแต่ละขา [00:12:04]
  pinMode(TRIGGER_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  // ตั้งค่า Servo
  doorServo.attach(SERVO_PIN);
  doorServo.write(0);     // เริ่มต้นให้ประตูปิดที่ 0 องศา (หรือจุดเริ่มต้น)
}

void loop() {
  long duration, distance;

  // ส่งสัญญาณ Ultrasonic ออกไปเพื่อตรวจจับวัตถุ [00:22:20]
  digitalWrite(TRIGGER_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIGGER_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIGGER_PIN, LOW);

  // รับค่าสะท้อนกลับเพื่อคำนวณระยะทาง
  duration = pulseIn(ECHO_PIN, HIGH);
  distance = duration / 58.2; // แปลงค่าเป็นเซนติเมตร [00:25:35]

  // เงื่อนไข: ถ้ามีวัตถุเข้ามาใกล้ระยะน้อยกว่าหรือเท่ากับ 10 ซม. [00:26:58]
  if (distance <= 10) { 
    dingdong();           // ส่งเสียงแจ้งเตือน
    
    // --- ส่วนที่แก้ไข: หมุนไปอีกฝั่งสุด (180 องศา) ---
    doorServo.write(180); // เปลี่ยนจาก 90 เป็น 180 เพื่อหมุนเปิดประตูไปอีกทาง
    // ---------------------------------------------
    
    delay(2000);          // เปิดค้างไว้ 2 วินาที [00:28:16]
    doorServo.write(0);   // สั่งให้ Servo กลับมาที่ 0 องศา (ปิดประตู)
  }

  delay(100); // หน่วงเวลาเล็กน้อยเพื่อป้องกันโปรแกรมรวน
}