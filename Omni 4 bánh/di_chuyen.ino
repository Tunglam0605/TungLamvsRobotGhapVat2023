/*
  Điều khiển di chuyển cho Omni 4 bánh
*/

void tien(int duty1)
{
  // Tăng dần duty để mượt
  if (duty < duty1) duty += 1;
  delay(1);
  tien1
  tien2
  tien3
  tien4
}

void lui(int duty1)
{
  if (duty < duty1) duty += 1;
  delay(1);
  lui1
  lui2
  lui3
  lui4
}

void quay_phai(int duty)
{
  // Quay phải tại chỗ
  tien1
  lui2
  lui3
  tien4
}

void quay_trai(int duty)
{
  // Quay trái tại chỗ
  lui1
  lui4
  tien2
  tien3
}

void phai(int duty1)
{
  if (duty < duty1) duty += 1;
  delay(1);
  tien1
  lui4
  analogWrite(banh21, duty); analogWrite(banh22, 0);
  tien3
}

void trai(int duty1)
{
  if (duty < duty1) duty += 1;
  delay(1);
  lui1
  analogWrite(banh41, 0); analogWrite(banh42, duty);
  tien2
  lui3
}

void dung()
{
  analogWrite(banh11, 0);
  analogWrite(banh12, 0);
  analogWrite(banh21, 0);
  analogWrite(banh22, 0);
  analogWrite(banh31, 0);
  analogWrite(banh32, 0);
  analogWrite(banh41, 0);
  analogWrite(banh42, 0);
}
