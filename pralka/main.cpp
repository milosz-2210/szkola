
#include <Keypad.h>
#include <Adafruit_LiquidCrystal.h>

// LCD I2C
Adafruit_LiquidCrystal lcd(0);

// Klawiatura 4x4
const byte ROWS = 4;
const byte COLS = 4;

char keys[ROWS][COLS] = {
  {'1', '2', '3', 'A'},
  {'4', '5', '6', 'B'},
  {'7', '8', '9', 'C'},
  {'*', '0', '#', 'D'}
};

// Podlaczenie klawiatury
byte rowPins[ROWS] = {7, 6, 5, 4};
byte colPins[COLS] = {3, 2, 1, 0};

Keypad klawiatura = Keypad(
  makeKeymap(keys),
  rowPins,
  colPins,
  ROWS,
  COLS
);

// Piny elementow
const int SILNIK = 10;

const int LED_NIEBIESKA = A0;
const int LED_ZIELONA = A1;
const int LED_CZERWONA = A2;

// Maszyna stanow
enum Stany {
  PRALKA_IDLE,
  MENU,
  POBIERANIE_WODY,
  PRANIE,
  PLUKANIE,
  WIROWANIE,
  STOP_WODA,
  STOP_PRANIE,
  STOP_PLUKANIE,
  STOP_WIROWANIE,
  ZAKONCZONE
};

Stany stan = PRALKA_IDLE;

// Nazwy stanow
const char* nazwaStanu() {
  switch (stan) {
    case PRALKA_IDLE: return "IDLE";
    case MENU: return "MENU";
    case POBIERANIE_WODY: return "POBIERANIE WODY";
    case PRANIE: return "PRANIE";
    case PLUKANIE: return "PLUKANIE";
    case WIROWANIE: return "WIROWANIE";
    case STOP_WODA: return "STOP - WODA";
    case STOP_PRANIE: return "STOP - PRANIE";
    case STOP_PLUKANIE: return "STOP - PLUKANIE";
    case STOP_WIROWANIE: return "STOP - WIROWANIE";
    case ZAKONCZONE: return "ZAKONCZONE";
  }

  return "";
}

// Sterowanie silnikiem i diodami LED
void sterowanieElementami() {

  // Wylaczenie wszystkich elementow
  digitalWrite(SILNIK, LOW);

  digitalWrite(LED_NIEBIESKA, LOW);
  digitalWrite(LED_ZIELONA, LOW);
  digitalWrite(LED_CZERWONA, LOW);

  switch (stan) {

    // Pobieranie wody - LED niebieska
    case POBIERANIE_WODY:
      digitalWrite(SILNIK, HIGH);
      digitalWrite(LED_NIEBIESKA, HIGH);
      break;

    // Pranie, plukanie, wirowanie - LED zielona
    case PRANIE:
    case PLUKANIE:
    case WIROWANIE:
      digitalWrite(SILNIK, HIGH);
      digitalWrite(LED_ZIELONA, HIGH);
      break;

    // Wszystkie stany STOP - LED czerwona
    case STOP_WODA:
    case STOP_PRANIE:
    case STOP_PLUKANIE:
    case STOP_WIROWANIE:
      digitalWrite(LED_CZERWONA, HIGH);
      break;

    // IDLE, MENU i ZAKONCZONE - wszystko wylaczone
    default:
      break;
  }
}

// Wyswietlanie informacji na LCD
void pokazLCD() {

  lcd.clear();

  lcd.setCursor(0, 0);
  lcd.print(nazwaStanu());

  lcd.setCursor(0, 1);

  switch (stan) {

    case PRALKA_IDLE:
    case MENU:
    case ZAKONCZONE:
      lcd.print("1 - START");
      break;

    case POBIERANIE_WODY:
    case PRANIE:
    case PLUKANIE:
    case WIROWANIE:
      lcd.print("2 STOP  4 DALEJ");
      break;

    case STOP_WODA:
    case STOP_PRANIE:
    case STOP_PLUKANIE:
    case STOP_WIROWANIE:
      lcd.print("1 WZNOW 3 RESET");
      break;
  }
}

// Obsluga przyciskow i zmiana stanow
void obslugaPrzycisku(char przycisk) {

  switch (stan) {

    case PRALKA_IDLE:
      if (przycisk == '1')
        stan = MENU;
      break;

    case MENU:
      if (przycisk == '1')
        stan = POBIERANIE_WODY;
      break;

    case POBIERANIE_WODY:
      if (przycisk == '2')
        stan = STOP_WODA;
      else if (przycisk == '4')
        stan = PRANIE;
      break;

    case STOP_WODA:
      if (przycisk == '1')
        stan = POBIERANIE_WODY;
      else if (przycisk == '3')
        stan = ZAKONCZONE;
      break;

    case PRANIE:
      if (przycisk == '2')
        stan = STOP_PRANIE;
      else if (przycisk == '4')
        stan = PLUKANIE;
      break;

    case STOP_PRANIE:
      if (przycisk == '1')
        stan = PRANIE;
      else if (przycisk == '3')
        stan = ZAKONCZONE;
      break;

    case PLUKANIE:
      if (przycisk == '2')
        stan = STOP_PLUKANIE;
      else if (przycisk == '4')
        stan = WIROWANIE;
      break;

    case STOP_PLUKANIE:
      if (przycisk == '1')
        stan = PLUKANIE;
      else if (przycisk == '3')
        stan = ZAKONCZONE;
      break;

    case WIROWANIE:
      if (przycisk == '2')
        stan = STOP_WIROWANIE;
      else if (przycisk == '4')
        stan = ZAKONCZONE;
      break;

    case STOP_WIROWANIE:
      if (przycisk == '1')
        stan = WIROWANIE;
      else if (przycisk == '3')
        stan = ZAKONCZONE;
      break;

    case ZAKONCZONE:
      if (przycisk == '1')
        stan = PRALKA_IDLE;
      break;
  }

  // Aktualizacja diod, silnika i LCD
  sterowanieElementami();
  pokazLCD();
}

// Konfiguracja Arduino
void setup() {

  pinMode(SILNIK, OUTPUT);

  pinMode(LED_NIEBIESKA, OUTPUT);
  pinMode(LED_ZIELONA, OUTPUT);
  pinMode(LED_CZERWONA, OUTPUT);

  // Uruchomienie LCD Adafruit
  lcd.begin(16, 2);
  lcd.setBacklight(1);

  // Stan poczatkowy
  stan = PRALKA_IDLE;

  sterowanieElementami();
  pokazLCD();
}

// Glowna petla programu
void loop() {

  char przycisk = klawiatura.getKey();

  if (przycisk != NO_KEY) {
    obslugaPrzycisku(przycisk);
  }
}
