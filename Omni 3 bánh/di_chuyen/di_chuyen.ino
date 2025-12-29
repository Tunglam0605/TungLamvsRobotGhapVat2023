/*
  Điều khiển di chuyển cho Omni 3 bánh
  Các macro tien2/lui2... đã định nghĩa ở file chính.
*/

void tien(int duty)
{
  // Tiến thẳng
  tien2
  tien3
  analogWrite(banh11, 0);
  analogWrite(banh12, 0);
}

void lui(int duty)
{
  // Lùi thẳng
  lui2
  lui3
  analogWrite(banh11, 0);
  analogWrite(banh12, 0);
}

void quay_phai(int duty)
{
  // Quay phải tại chỗ
  trai1
  tien2
  lui3
}

void quay_trai(int duty)
{
  // Quay trái tại chỗ
  phai1
  lui2
  tien3
}

void phai(int duty)
{
  // Đi ngang phải
  trai1
  lui2a
  tien3a
}

void trai(int duty)
{
  // Đi ngang trái
  phai1
  tien2a
  lui3a
}

void dung()
{
  // Dừng toàn bộ bánh
  analogWrite(banh11, 0);
  analogWrite(banh12, 0);
  analogWrite(banh21, 0);
  analogWrite(banh22, 0);
  analogWrite(banh31, 0);
  analogWrite(banh32, 0);
}
