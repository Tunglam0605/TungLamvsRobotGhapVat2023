/*
  ver_5_robot_3_bac_tu_do_co_gia_toc - Robot gắp vật Omni 4 bánh
  Tác giả: Trần Văn Phong

  Mô tả:
  - Điều khiển 3 động cơ bước (3 bậc tự do) bằng AccelStepper.
  - Điều khiển 4 bánh omni.
  - Nhận dữ liệu joystick qua Serial3.

  Sơ đồ chân chính (Arduino Mega 2560):
  - Stepper 1: PUL D2, DIR D3, ENA D19
  - Stepper 2: PUL D45, DIR D47, ENA D20
  - Stepper 3: PUL D44, DIR D46, ENA D21
  - Servo kẹp: D13
  - CTHT: D53, D32, D30
  - Omni 4 bánh: D6/D7, D10/D11, D8/D9, D4/D5
*/

// Khai báo động cơ bước
  #include <AccelStepper.h>
  int Step1 = 2;  int Dir1 = 3;  int ena1 = 19;
  AccelStepper khau_1(1, Step1, Dir1, ena1);
  int Step2 = 45; int Dir2 = 47; int ena2 = 20;
  AccelStepper khau_3(1, Step2, Dir2, ena2);
  int Step3 = 44; int Dir3 = 46; int ena3 = 21;
  AccelStepper khau_2(1, Step3, Dir3, ena3);

  int16_t speed1 = 2000;
  int16_t speed2 = 2000;
  int16_t speed3 = 2000;
  bool doi_toc = 0;

// Khai báo Servo
  #include <Servo.h>
  int servo = 13;
  int goc;
  Servo myServo;

// Dữ liệu joystick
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
  int duty1;
  int duty2 = 200, duty3 = 90;
  unsigned long time = 0;
  bool mode = 1; // 0: stepper, 1: bánh
  bool Toc_do = 0;
  bool Thay_toc = 0;

// Khai báo chân
  #define ctht_1 53
  #define ctht_2 32
  #define ctht_3 30

  #define banh11 6
  #define banh12 7
  #define banh21 10
  #define banh22 11
  #define banh31 8
  #define banh32 9
  #define banh41 4
  #define banh42 5

  #define tien1   analogWrite(banh11,duty); analogWrite(banh12,0);
  #define lui1    analogWrite(banh11,0); analogWrite(banh12,duty);

  #define lui2    analogWrite(banh21,duty); analogWrite(banh22,0);
  #define tien2   analogWrite(banh21,0); analogWrite(banh22,duty);

  #define tien3   analogWrite(banh31,duty); analogWrite(banh32,0);
  #define lui3    analogWrite(banh31,0); analogWrite(banh32,duty);

  #define lui4    analogWrite(banh41,duty); analogWrite(banh42,0);
  #define tien4   analogWrite(banh41,0); analogWrite(banh42,duty);

  bool ve_home = 1;
  bool hienthi = 0;
  int start = 0;
  int dem = 0;
  bool reset_timer1 = 0;
  bool reset_timer2 = 0;
  bool temp = 0;
  bool kep = 0;
  int buoc = 0;

  // Các vị trí preset (gắp/thả)
  int16_t a1 = -540, a2 = 1167, a3 = 1161;
  int16_t b1 = -1400, b2 = 1296, b3 = 708;
  int16_t c1 = -751, c2 = 1204, c3 = 1102;
  int16_t d1 = -1479, d2 = 1296, d3 = 708;
  int16_t e1 = -393, e2 = 1194, e3 = 1067;
  int16_t f1 = -1563, f2 = 1296, f3 = 708;
  int16_t g1 = -731, g2 = 1241, g3 = 876;
  int16_t h1 = -1647, h2 = 1296, h3 = 708;
  int16_t i1 = -567, i2 = 1241, i3 = 876;
  int16_t j1 = -1747, j2 = 1296, j3 = 708;
  int16_t k1 = -442, k2 = 1268, k3 = 827;
  int16_t l1 = -1663, l2 = 1234, l3 = 833;
  int16_t m1 = -950, m2 = 1232, m3 = 939;
  int16_t n1 = -1754, n2 = 1320, n3 = 631;
  int16_t o1 = -891, o2 = 1328, o3 = 727;
  int16_t p1 = -1640, p2 = 1226, p3 = 801;
  int16_t q1 = -259, q2 = 1275, q3 = 844;
  int16_t r1 = -1828, r2 = 1301, r3 = 665;
  int16_t s1 = -304, s2 = 1395, s3 = 496;
  int16_t t1 = -1828, t2 = 1301, t3 = 665;

  bool ispress1,ispress2,ispress3,ispress4,ispress5,ispress6,ispress7,ispress8,ispress9,ispress10,ispress11,ispress12,ispress13,ispress14;

  unsigned long timer1;
  unsigned long timer2;
  unsigned long timer3;

  String b = "";

  int duty = 0;
  int toc_quay = 0;
  int p = 0;

  void setup() {
    thiet_lap();
  }

  void loop()
  {
    PID();
    ps2();
    if (!ve_home) home();

    // Quay tự động theo timer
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
      if (millis() - timer3 > 740)
      {
        dung();
        toc_quay = 4;
      }
      Serial.println("Dang quay");
    }
  }

  // Đọc dữ liệu joystick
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
      ch1 = ch;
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

