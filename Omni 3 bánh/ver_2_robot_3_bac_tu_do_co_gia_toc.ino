/*
  ver_2_robot_3_bac_tu_do_co_gia_toc - Robot gắp vật Omni 3 bánh
  Tác giả: Trần Văn Phong

  Mô tả:
  - Điều khiển 3 động cơ bước (3 bậc tự do) bằng AccelStepper.
  - Điều khiển 3 bánh omni (di chuyển/đổi hướng).
  - Nhận dữ liệu joystick qua Serial3 (từ tay cầm/board trung gian).
  - Có các tọa độ preset để gắp/thả vật.

  Sơ đồ chân chính (Arduino Mega 2560):
  - Stepper 1: PUL D2, DIR D3, ENA D19
  - Stepper 2: PUL D4, DIR D42, ENA D20
  - Stepper 3: PUL D44, DIR D13, ENA D21
  - Servo kẹp: D46
  - CTHT: D52, D24, D22
  - Omni 3 bánh: D10/D9, D5/D6, D7/D8
*/

#include <AccelStepper.h> // Thư viện điều khiển động cơ bước

// Khai báo Stepper (PUL, DIR, ENA)
int Step1 = 2;  int Dir1 = 3;  int ena1 = 19;
AccelStepper khau_1(1, Step1, Dir1, ena1); // 1 = driver
int Step2 = 4;  int Dir2 = 42; int ena2 = 20;
AccelStepper khau_2(1, Step2, Dir2, ena2);
int Step3 = 44; int Dir3 = 13; int ena3 = 21;
AccelStepper khau_3(1, Step3, Dir3, ena3);

// Tốc độ stepper
int16_t speed1 = 1000;
int16_t speed2 = 1000;
int16_t speed3 = 1000;
bool doi_toc = 0; // Đổi tốc độ chậm/nhanh
int toc_quay = 0; // Trạng thái quay tự động
int duty1 = 100;  // Tốc độ quay tại chỗ

#include <Servo.h>
int servo = 46; // Chân servo kẹp
int goc;
Servo myServo;

// Dữ liệu joystick nhận từ Serial3
char ch;
char ch1;
char luu1;
String LX; int LX1;
String LY; int LY1;
String RX; int RX1;
String RY; int RY1;
String luu3;
String luu4;
bool a = 0;

unsigned long time = 0;
bool mode = 1; // 0: điều khiển stepper, 1: điều khiển bánh

// Công tắc hành trình
#define ctht_1 52
#define ctht_3 22
#define ctht_2 24

// Chân điều khiển 3 bánh omni
#define banh11 10
#define banh12 9
#define banh21 5
#define banh22 6
#define banh31 7
#define banh32 8

// Macro quay bánh (dùng biến duty)
#define trai1   analogWrite(banh11,duty); analogWrite(banh12,0);
#define phai1   analogWrite(banh11,0); analogWrite(banh12,duty);

#define tien2   analogWrite(banh21,duty); analogWrite(banh22,0);
#define lui2    analogWrite(banh21,0); analogWrite(banh22,duty);

#define tien2a  analogWrite(banh21,duty*0.6); analogWrite(banh22,0);
#define lui2a   analogWrite(banh21,0); analogWrite(banh22,duty*0.6);

#define tien3   analogWrite(banh31,duty); analogWrite(banh32,0);
#define lui3    analogWrite(banh31,0); analogWrite(banh32,duty);

#define tien3a  analogWrite(banh31,duty*0.6); analogWrite(banh32,0);
#define lui3a   analogWrite(banh31,0); analogWrite(banh32,duty*0.6);

// Biến trạng thái chương trình
int start = 0;
int dem = 0;
int buoc = 0;
bool reset_timer1 = 0;
bool reset_timer2 = 0;
bool temp = 0;
bool kep = 0;       // Trạng thái kẹp
bool ve_home = 1;   // Đã về home hay chưa
bool hienthi = 0;

// Các vị trí preset gắp/thả (theo bước)
// Vị trí lấy vật 1
int16_t a1 = -540, a2 = 1167, a3 = 1161;
// Vị trí thả vật 1
int16_t b1 = -1400, b2 = 1296, b3 = 708;

// Vị trí lấy vật 2
int16_t c1 = -751, c2 = 1204, c3 = 1102;
// Vị trí thả vật 2
int16_t d1 = -1479, d2 = 1296, d3 = 708;

// Vị trí lấy vật 3
int16_t e1 = -393, e2 = 1194, e3 = 1067;
// Vị trí thả vật 3
int16_t f1 = -1563, f2 = 1296, f3 = 708;

// Vị trí lấy vật 4
int16_t g1 = -731, g2 = 1241, g3 = 876;
// Vị trí thả vật 4
int16_t h1 = -1647, h2 = 1296, h3 = 708;

// Vị trí lấy vật 5
int16_t i1 = -567, i2 = 1241, i3 = 876;
// Vị trí thả vật 5
int16_t j1 = -1747, j2 = 1296, j3 = 708;

// Vị trí lấy vật 6
int16_t k1 = -442, k2 = 1268, k3 = 827;
// Vị trí thả vật 6
int16_t l1 = -1663, l2 = 1234, l3 = 833;

// Vị trí lấy vật 7
int16_t m1 = -950, m2 = 1232, m3 = 939;
// Vị trí thả vật 7
int16_t n1 = -1754, n2 = 1320, n3 = 631;

// Vị trí lấy vật 8
int16_t o1 = -891, o2 = 1328, o3 = 727;
// Vị trí thả vật 8
int16_t p1 = -1640, p2 = 1226, p3 = 801;

// Vị trí lấy vật 9
int16_t q1 = -259, q2 = 1275, q3 = 844;
// Vị trí thả vật 9
int16_t r1 = -1828, r2 = 1301, r3 = 665;

// Vị trí lấy vật 10
int16_t s1 = -304, s2 = 1395, s3 = 496;
// Vị trí thả vật 10
int16_t t1 = -1828, t2 = 1301, t3 = 665;

// Vị trí đổi (preset đặc biệt)
int16_t L1 = -491, L2 = 890, L3 = 1217;

// Cờ chống nhấn lặp
bool ispress1,ispress2,ispress3,ispress4,ispress5,ispress6,ispress7,ispress8,ispress9,ispress10,ispress11,ispress12,ispress13,ispress14;

unsigned long timer1;
unsigned long timer2;
unsigned long timer3;
int quay = 0;

String b = "";

void setup()
  {
  thiet_lap(); // Hàm cấu hình phần cứng
  }

void loop()
  {
  PID();  // Đọc dữ liệu joystick từ Serial3
  ps2();  // Điều khiển theo dữ liệu đọc

  // Reset tay kẹp về home
  if (!ve_home) home();

  // Chạy tự động theo preset
  if (start && ve_home)
    {
    if (start == 1)  run(a1,a2,a3);
    // Các vị trí khác đang tắt (mở lại khi cần)
    if (start == 30) run(L1,L2,L3);
    }

  // Xử lý quay tự động (theo timer)
  if (toc_quay == 1)
    {
      quay_phai(200);
      if (millis() - timer3 > 800)
      {
        dung();
        toc_quay = 2;
      }
      Serial.println("Dang quay");
    }
    if (toc_quay == 3)
    {
      quay_phai(200);
      if (millis() - timer3 > 700)
      {
        dung();
        toc_quay = 4;
      }
      Serial.println("Dang quay");
    }
  }

// Đọc dữ liệu joystick từ Serial3
void PID()
  {
  while (Serial3.available())
    {
    ch = Serial3.read();
    if (ch == '\n')
      {
      luu1 = ' ';
      if (LX != "") LX1 = LX.toInt() - 128;
      if (LY != "") LY1 = LY.toInt() - 127;
      if (RX != "") RX1 = RX.toInt() - 128;
      if (RY != "") RY1 = RY.toInt() - 127;
      LY = ""; RY = ""; LX = ""; RX = "";
      break;
      }

    ch1 = ch; // Lưu ký tự điều khiển nút

    // Giao thức: P/LX, W/LY, Q/RY, S/RX
    if (luu1 == 'P' && ch != 'W') LX += ch;
    if (luu1 == 'W' && ch != 'P') LY += ch;
    if (luu1 == 'Q' && ch != 'S') RY += ch;
    if (luu1 == 'S' && ch != 'Q') RX += ch;

    if (ch == 'W') luu1 = 'W';
    if (ch == 'P') luu1 = 'P';
    if (ch == 'Q') luu1 = 'Q';
    if (ch == 'S') luu1 = 'S';
    }
  }

