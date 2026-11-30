🧺 Pralka automatyczna – Arduino
Opis projektu

Projekt przedstawia symulację działania pralki automatycznej z wykorzystaniem Arduino. Sterowanie odbywa się za pomocą klawiatury 4x4, a informacje o aktualnym stanie urządzenia wyświetlane są na LCD 16x2.

Wykorzystane elementy
Arduino
Wyświetlacz LCD 16x2 I2C
Klawiatura 4x4
Silnik
3 diody LED (niebieska, zielona, czerwona)
Sterowanie
Przycisk	Funkcja
1	Start / wznowienie
2	Stop
3	Reset
4	Następny etap
Stany pralki
IDLE
MENU
Pobieranie wody
Pranie
Płukanie
Wirowanie
Zakończone
Stany STOP dla poszczególnych etapów
Sygnalizacja LED
🔵 Niebieska – pobieranie wody
🟢 Zielona – pranie, płukanie, wirowanie
🔴 Czerwona – zatrzymanie programu
Technologie i biblioteki
C++ / Arduino IDE
Keypad.h
Adafruit_LiquidCrystal.h
Uruchomienie
Podłącz elementy do Arduino.
Zainstaluj wymagane biblioteki.
Otwórz kod w Arduino IDE.
Wgraj program na płytkę.

Projekt edukacyjny – symulacja pralki automatycznej z wykorzystaniem Arduino.
<img width="1238" height="807" alt="Zrzut ekranu 2026-11-30 111945" src="https://github.com/user-attachments/assets/20952627-3b47-4f25-a480-b4a6141d4b64" />
