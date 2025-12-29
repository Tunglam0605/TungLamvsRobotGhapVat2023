/*
  ps2() - Xử lý dữ liệu joystick và nút (Omni 3 bánh)
  - mode = 0: điều khiển stepper
  - mode = 1: điều khiển bánh xe
*/

void ps2()
{

   if (!mode)  // Điều khiển các khâu stepper
    {
    // Trục Y trái: khâu 3 tiến/lùi
    if (30 >= LX1 && LX1 >= -30 && -10 >= LY1 && LY1 >= -127)
      {
      khau_3.setSpeed(-speed3);
      khau_3.runSpeed();
      }
    if (30 >= LX1 && LX1 >= -30 && 10 <= LY1 && LY1 <= 128)
      {
      khau_3.setSpeed(speed3);
      khau_3.runSpeed();
      }

    // Trục X: khâu 1 quay trái/phải
    if ((30 < RX1 && RX1 <= 127 && 30 >= RY1 && RY1 >= -30) || (30 < LX1 && LX1 <= 127 && 30 >= LY1 && LY1 >= -30))
      {
      khau_1.setSpeed(speed1);
      khau_1.runSpeed();
      }
    if ((-30 >= RX1 && RX1 >= -128 && 30 >= RY1 && RY1 >= -30) || (-30 >= LX1 && LX1 >= -128 && 30 >= LY1 && LY1 >= -30))
      {
      khau_1.setSpeed(-speed1);
      khau_1.runSpeed();
      }

    // Trục Y phải: khâu 2 tiến/lùi
    if (30 >= RX1 && RX1 >= -30 && RY1 <= -10 && RY1 >= -127)
      {
      khau_2.setSpeed(speed2);
      khau_2.runSpeed();
      }
    if (30 >= RX1 && RX1 >= -30 && 10 <= RY1 && RY1 <= 128)
      {
      khau_2.setSpeed(-speed2);
      khau_2.runSpeed();
      }
    }

   if (mode)  // Điều khiển bánh xe
    {
    if ((30 >= LX1 && LX1 >= -30 && -10 >= LY1 && LY1 >= -127) || (30 >= RX1 && RX1 >= -30 && RY1 <= -10 && RY1 >= -127))
      {
      tien(255);
      Serial.println("Tien");
      }
    if ((30 >= LX1 && LX1 >= -30 && 10 <= LY1 && LY1 <= 128) || (30 >= RX1 && RX1 >= -30 && 10 <= RY1 && RY1 <= 128))
      {
      lui(255);
      Serial.println("Lui");
      }
    if (-30 >= LX1 && LX1 >= -128 && 30 >= LY1 && LY1 >= -30)
      {
      phai(255);
      Serial.println("Trai");
      }
    if (30 < LX1 && LX1 <= 127 && 30 >= LY1 && LY1 >= -30)
      {
      trai(255);
      Serial.println("Phai");
      }
    if (30 < RX1 && RX1 <= 127 && 30 >= RY1 && RY1 >= -30)
      {
      quay_phai(duty1);
      Serial.println("Quay phai");
      }
    if (-30 >= RX1 && RX1 >= -128 && 30 >= RY1 && RY1 >= -30)
      {
      quay_trai(duty1);
      Serial.println("Quay trai");
      }
    if (RX1 == 0 && RY1 == 0 && LX1 == 0 && LY1 == 0 && !start)
        {
        dung();
        }
    }

    // Xử lý nút theo ký tự ch1
    if (ch1 == 'H') // start
      {
      delay(10);
      if (ch1 == 'H' && !ispress1)
        {
        Serial.println("start");
        ispress1 = 1;
        }
      }
    else
      {
      ispress1 = 0;
      }

    if (ch1 == 'G') // select
      {
      delay(10);
      if (ch1 == 'G' && !ispress5)
        {
        Serial.println("select");
        start = 0;
        ispress5 = 1;
        }
      }
    else
      {
      ispress5 = 0;
      }

    if (ch1 == 'L') // circle
      {
      if (ch1 == 'L' && !ispress2)
        {
        delay(6);
        Serial.println("circle");
        mode = !mode;
        Serial.println("Mode: " + String(mode));
        ispress2 = 1;
        }
      }
    else
      {
      ispress2 = 0;
      }

    if (ch1 == 'I') // triangle
      {
      delay(10);
      if (ch1 == 'I' && !ispress3)
        {
        Serial.print("Vi tri khau 1: "); Serial.println(khau_1.currentPosition());
        Serial.print("Vi tri khau 2: "); Serial.println(khau_2.currentPosition());
        Serial.print("Vi tri khau 3: "); Serial.println(khau_3.currentPosition());
        ispress3 = 1;
        }
      }
    else
     {
     ispress3 = 0;
     }

    if (ch1 == 'K') // square
     {
     delay(10);
     if (ch1 == 'K' && !ispress4)
      {
      delay(20);
      if (start == 0) start = 0;
      start += 1;
      Serial.println("square");
      ispress4 = 1;
      }
      }
    else
      {
      ispress4 = 0;
      }

    if (ch1 == 'J') // cross
      {
      delay(10);
      if (ch1 == 'J' && !ispress6)
        {
        khau_1.setSpeed(0);
        khau_2.setSpeed(0);
        khau_3.setSpeed(0);
        if (start != 0) start -= 1;
        ve_home = !ve_home;
        ispress6 = 1;
        }
      }
    else
      {
      ispress6 = 0;
      }

    if (ch1 == 'N') // R2
      {
      delay(100);
      if (ch1 == 'N' && !ispress7)
        {
        Serial.println("R2");
           if (!mode)
           {
            kep = !kep;
            if (kep == 1) myServo.write(95);
            if (kep == 0) myServo.write(40);
            ispress7 = 1;
           }
        }
      }
    else
      {
      ispress7 = 0;
      }

    if (ch1 == 'E') // L1
      {
      delay(100);
      if (ch1 == 'E' && !ispress8)
        {
        doi_toc = !doi_toc;
        if (doi_toc)
          {
          speed1 = 400;
          speed2 = 400;
          speed3 = 400;
          }
        if (!doi_toc)
          {
          speed1 = 1000;
          speed2 = 1000;
          speed3 = 1000;
          }
        Serial.println("L1");
        ispress8 = 1;
        }
      }
    else
      {
      ispress8 = 0;
      }

    if (ch1 == 'F') // L2
    {
      if (ch1 == 'F' && !ispress9)
      {
        delay(150);
        Serial.println("L2");
        timer3 = millis();
        toc_quay += 1;
        if (toc_quay > 4) toc_quay = 1;
        ispress9 = 1;
      }
    }
    else
    {
      ispress9 = 0;
    }

    if (ch1 == 'C') // pad left
    {
      delay(100);
      if (ch1 == 'C' && !ispress10)
      {
        Serial.println("pad left");
        ispress10 = 1;
      }
    }
    else
    {
      ispress10 = 0;
    }

    if (ch1 == 'D') // pad right
    {
      delay(100);
      if (ch1 == 'D' && !ispress11)
      {
        Serial.println("pad right");
        ispress11 = 1;
      }
    }
    else
    {
      ispress11 = 0;
    }

    if (ch1 == 'A') // pad up
    {
      delay(100);
      if (ch1 == 'A' && !ispress12)
      {
        Serial.println("pad up");
        start = 30;
        ispress12 = 1;
      }
    }
    else
    {
      ispress12 = 0;
    }

    if (ch1 == 'B') // pad down
    {
      delay(100);
      if (ch1 == 'B' && !ispress13)
      {
        Serial.println("pad down");
        ispress13 = 1;
      }
    }
    else
    {
      ispress13 = 0;
    }

    if (ch1 == 'M') // R1
    {
      if (ch1 == 'M' && !ispress14)
      {
        delay(100);
        mode = !mode;
        Serial.println("R1");
        Serial.println("Mode: " + String(mode));
        ispress14 = 1;
      }
    }
    else
    {
      ispress14 = 0;
    }

    ch1 = ' ';
}
