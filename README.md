<div align="center">
  <h1>Robot Gap Vat 2023</h1>
  <p><strong>Bo du an robot gap vat: Omni 3 banh va Omni 4 banh</strong></p>
  <p>3 bac tu do + servo kep + dieu khien banh</p>
  <p>Tac gia: Tung Lam Automatic</p>
  <p>
    <img src="https://img.shields.io/badge/Board-Arduino%20Mega-0B7C3E" />
    <img src="https://img.shields.io/badge/Drive-Omni-1D4ED8" />
    <img src="https://img.shields.io/badge/Actuator-Stepper%20%2B%20Servo-F97316" />
  </p>
</div>

---

## Gioi thieu
Thu muc nay gom 2 phien ban robot gap vat: Omni 3 banh va Omni 4 banh. Moi phien ban dieu khien 3 dong co buoc (3 bac tu do) va 1 servo kep, dong thoi dieu khien banh de di chuyen.

## Cau truc thu muc
- `Omni 3 banh/` - phien ban 3 banh omni.
- `Omni 4 banh/` - phien ban 4 banh omni.

Moi thu muc con gom cac file:
- `ver_*.ino` - file chinh.
- `set_up.ino` - khoi tao chan va thong so.
- `ps2.ino` - xu ly du lieu joystick/nut.
- `toa_do.ino` - home va preset toa do.
- `di_chuyen.ino` - ham di chuyen banh.

## Thu vien can thiet
- `AccelStepper` (dieu khien stepper).
- `Servo`.

## So do chan (tom tat)
### Omni 3 banh
- Stepper1: PUL D2, DIR D3, ENA D19
- Stepper2: PUL D4, DIR D42, ENA D20
- Stepper3: PUL D44, DIR D13, ENA D21
- Servo kep: D46
- CTHT: D52, D24, D22
- Banh: D10/D9, D5/D6, D7/D8

### Omni 4 banh
- Stepper1: PUL D2, DIR D3, ENA D19
- Stepper2: PUL D45, DIR D47, ENA D20
- Stepper3: PUL D44, DIR D46, ENA D21
- Servo kep: D13
- CTHT: D53, D32, D30
- Banh: D6/D7, D10/D11, D8/D9, D4/D5

## Cach nap
1. Mo file `ver_*.ino` trong thu muc con tuong ung.
2. Cai dat thu vien can thiet.
3. Chon board Arduino Mega 2560 va nap code.
4. Kiem tra CTHT va chieu quay dong co.

## Luu y
- Noi chung GND giua Arduino va nguon dong co.
- Dieu chinh gia tri speed va toa do preset theo thuc te co khi.

## Tac gia
Tung Lam Automatic

