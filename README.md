# Mini Shell — Operatsion tizimlar, 4-topshiriq

## Talaba ma'lumotlari

- **F.I.Sh.:** Ism Familiya (o'zingiz kiriting)
- **Guruh:** Guruhingizni kiriting
- **Fan:** Operatsion tizimlar
- **Mavzu:** `fork()`, `execvp()`, `waitpid()` yordamida Mini Shell

## Loyiha haqida

Mini Shell — C tilida yozilgan sodda buyruqlar interpretatori. U foydalanuvchidan buyruq qabul qiladi. Ichki buyruqlar (`cd`, `pwd`, `help`, `exit`) shell ichida bajariladi. Boshqa buyruqlar uchun yangi child process yaratiladi.

## Operatsion tizim tushunchalari

- `fork()` — yangi child process yaratadi.
- `execvp()` — child process ichida ko'rsatilgan dasturni ishga tushiradi.
- `waitpid()` — parent process child process tugashini kutadi.
- `chdir()` — joriy ish katalogini o'zgartiradi.
- `getcwd()` — joriy katalog yo'lini oladi.

## Muhim: Windows'da qaysi terminal kerak?

Bu loyiha POSIX API (`fork`, `execvp`, `waitpid`) dan foydalanadi. Siz o'rnatgan **MSYS2 UCRT64** kompilyatori native Windows dasturlarini yaratadi va POSIX `fork()` funksiyasini taqdim etmaydi.

Shuning uchun aynan shu loyiha uchun **MSYS2 MSYS** terminali va uning `/usr/bin/gcc` kompilyatori ishlatiladi. Start menyusidan `MSYS2 MSYS` ni oching. `MSYS2 UCRT64` emas.

## 1. GCC o'rnatish (MSYS2 MSYS terminalida)

Quyidagini bajaring:

```bash
pacman -S --needed base-devel gcc
```

O'rnatish tasdig'i so'ralsa, `Y` kiriting.

Tekshirish:

```bash
gcc --version
which gcc
```

`which gcc` natijasi `/usr/bin/gcc` bo'lishi kerak.

## 2. Loyihani kompilyatsiya qilish

MSYS2 MSYS terminalida loyiha papkasiga o'ting. Agar papka Windows Desktop ichida bo'lsa, misol:

```bash
cd /c/Users/USERNAME/Desktop/Mini_Shell_Loyiha
```

`USERNAME` o'rniga Windows foydalanuvchi papkangiz nomini yozing.

Kompilyatsiya:

```bash
gcc -std=c11 -Wall -Wextra -pedantic main.c -o mini_shell
```

Ishga tushirish:

```bash
./mini_shell
```

## 3. Sinab ko'rish

Shell ichida quyidagilarni ketma-ket sinang:

```text
help
pwd
ls
whoami
cd ..
pwd
exit
```

MSYS2 MSYS terminali ichida `ls`, `whoami` kabi buyruqlar mavjud. `cd` shellning o'z processida bajariladi, shuning uchun katalog o'zgarishi keyingi buyruqlarga ta'sir qiladi.

## 4. VS Code'da ishlash

1. VS Code'da loyiha papkasini oching.
2. `Terminal > New Terminal` orqali PowerShell emas, MSYS2 MSYS bash terminalini tanlang.
3. Agar MSYS2 terminal profili ro'yxatda bo'lmasa, loyiha papkasini MSYS2 MSYS terminalidan ochish yoki MSYS2 terminalida kompilyatsiya qilish mumkin.
4. Kompilyatsiya va ishga tushirish buyruqlarini yuqoridagi kabi bajaring.

## Fayllar

- `main.c` — Mini Shell dasturining manba kodi.
- `Makefile` — kompilyatsiya va ishga tushirish buyruqlari.
- `build.sh` — MSYS2 MSYS terminalida avtomatik yig'ish skripti.
- `README.md` — loyiha tavsifi va yo'riqnoma.
- `.gitignore` — kompilyatsiya natijalarini Git'dan chiqarib turadi.

## Cheklovlar

- Buyruq qatori maksimal 1023 belgidan iborat.
- Argumentlar soni 63 tagacha.
- Oddiy bir va ikki qo'shtirnoqli argumentlar qo'llab-quvvatlanadi.
- Pipe (`|`), redirect (`>`, `<`) va fon rejimi (`&`) hozircha amalga oshirilmagan.

## Muallif

Topshirishdan oldin F.I.Sh. va guruh ma'lumotlarini to'ldiring.
