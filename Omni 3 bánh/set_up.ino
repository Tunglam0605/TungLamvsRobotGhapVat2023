/*
  thiet_lap() - Cấu hình ban đầu cho Omni 3 bánh
*/

void thiet_lap()
{
  // Servo kẹp
  myServo.attach(servo);
  myServo.write(20); // Góc mở ban đầu

  // Serial debug
  Serial.begin(57600);

  // Cấu hình tốc độ và gia tốc stepper
  khau_1.setMaxSpeed(3000);
  khau_3.setMaxSpeed(3000);
  khau_2.setMaxSpeed(3000);
  khau_1.setAcceleration(3000);
  khau_2.setAcceleration(3000);
  khau_3.setAcceleration(3000);

  // CTHT
  pinMode(ctht_1, INPUT_PULLUP);
  pinMode(ctht_2, INPUT_PULLUP);
  pinMode(ctht_3, INPUT_PULLUP);

  // Bánh xe omni
  pinMode(banh11, OUTPUT);
  pinMode(banh12, OUTPUT);
  pinMode(banh21, OUTPUT);
  pinMode(banh22, OUTPUT);
  pinMode(banh31, OUTPUT);
  pinMode(banh32, OUTPUT);

  // Serial3 nhận dữ liệu joystick
  Serial3.begin(115200);
}
