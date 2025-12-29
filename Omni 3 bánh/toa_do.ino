/*
  Tọa độ và thuật toán về home / chạy preset (Omni 3 bánh)
*/

void home() {
  // Nếu cả 3 CTHT đã về vị trí gốc
  if (digitalRead(ctht_1) && !digitalRead(ctht_2) && !digitalRead(ctht_3)) {
    myServo.write(40); // Mở kẹp
    khau_1.setCurrentPosition(0);
    khau_2.setCurrentPosition(0);
    khau_3.setCurrentPosition(0);
    ve_home = 1;
  } else {
    // Chạy về home từng khâu theo CTHT
    if (!digitalRead(ctht_1)) {
      khau_1.setSpeed(1000);
      khau_1.runSpeed();
    }
    if (digitalRead(ctht_2)) {
      khau_2.setSpeed(-1000);
      khau_2.runSpeed();
    }
    if (digitalRead(ctht_3)) {
      khau_3.setSpeed(-1000);
      khau_3.runSpeed();
    }
  }
}

void run(int16_t vt1, int16_t vt2, int16_t vt3) {
  // Nếu đã tới đủ vị trí -> xử lý kẹp/thả
  if (khau_1.currentPosition() == vt1 && khau_2.currentPosition() == vt2 && khau_3.currentPosition() == vt3) {
    buoc = 0;
    reset_timer1 = 0;
    resettimer2();
    if (millis() - timer2 > 500)
    {
      if (start % 2 == 0) myServo.write(20);
      if (start % 2 == 1) myServo.write(90);
    }
    if (start == 30) start = 0;
  }
  else {
    reset_timer2 = 0;
    resettimer1();

    // Giai đoạn 1: đưa khâu 2/3 về gần vị trí
    if (millis() - timer1 < 1000 && start != 1) {
      if (start == 19)
      {
        khau_2.moveTo(vt2 - 300);
        khau_2.run();
      }
      else
      {
        khau_2.moveTo(vt2 - 400);
        khau_3.moveTo(vt3 - 400);
        khau_2.run();
        khau_3.run();
      }
    }

    // Giai đoạn 2: đưa cả 3 khâu về vị trí chuẩn
    if (millis() - timer1 > 1000 || start == 1) {
      khau_1.moveTo(vt1);
      khau_2.moveTo(vt2);
      khau_3.moveTo(vt3);
      khau_1.run();
      if (khau_1.distanceToGo() == 0)
      {
        khau_2.run();
        khau_3.run();
      }
    }
  }
}

void resettimer1() {
  if (!reset_timer1) {
    timer1 = millis();
    reset_timer1 = 1;
  }
}

void resettimer2() {
  if (!reset_timer2) {
    timer2 = millis();
    reset_timer2 = 1;
  }
}
