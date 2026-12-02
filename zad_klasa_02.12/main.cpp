
#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>

using namespace std;

// Klasa przechowuj¹ca dane jednego ucznia
class Uczen {
private:
    string imie;
    string nazwisko;
    string klasa;
    int nr;

public:
    // Wczytuje dane ucznia z pliku
    // Parametr: plik - referencja do pliku wejœciowego
    void wczytaj(ifstream &plik) {
        plik >> imie >> nazwisko >> klasa >> nr;
    }

    // Zapisuje dane ucznia do pliku
    // Parametr: plik - referencja do pliku wyjœciowego
    void zapisz(ofstream &plik) {
        plik << imie << " " << nazwisko << " "
             << klasa << " " << nr << endl;
    }

    // Wyœwietla dane ucznia na ekranie
    void wypisz() {
        cout << imie << " " << nazwisko
             << " " << klasa << " " << nr << endl;
    }

    // Zwraca nazwê klasy ucznia
    // Typ zwracany: string
    string pobierzKlase() {
        return klasa;
    }

    // Zwraca nazwisko ucznia
    // Typ zwracany: string
    string pobierzNazwisko() {
        return nazwisko;
    }
};


// Klasa przechowuj¹ca grupê uczniów jednej klasy
class Grupa {
private:
    string nazwa;              // Nazwa klasy
    vector<Uczen> uczniowie;   // Lista uczniów

public:
    // Konstruktor - ustawia nazwê grupy
    // Parametr n: nazwa klasy (domyœlnie pusty tekst)
    Grupa(string n = "") {
        nazwa = n;
    }

    // Dodaje ucznia do wektora
    // Parametr u: obiekt klasy Uczen
    void dodaj(Uczen u) {
        uczniowie.push_back(u);
    }

    // Wczytuje jednego ucznia z pliku i dodaje go do grupy
    // Parametr plik: plik wejœciowy
    void wczytaj(ifstream &plik) {
        Uczen u;
        u.wczytaj(plik);

        // Sprawdza, czy odczyt danych siê powiód³
        if (plik) {
            uczniowie.push_back(u);
        }
    }

    // Zapisuje wszystkich uczniów grupy do pliku
    // Parametr plik: plik wyjœciowy
    void zapisz(ofstream &plik) {
        for (int i = 0; i < uczniowie.size(); i++) {
            uczniowie[i].zapisz(plik);
        }
    }

    // Wyœwietla nazwê klasy i dane wszystkich uczniów
    void wypisz() {
        cout << "\nKlasa: " << nazwa << endl;

        for (int i = 0; i < uczniowie.size(); i++) {
            uczniowie[i].wypisz();
        }
    }

    // Sortuje uczniów alfabetycznie wed³ug nazwiska
    void sortuj() {
        sort(uczniowie.begin(), uczniowie.end(),
             [](Uczen a, Uczen b) {
                 // Porównuje nazwiska dwóch uczniów
                 return a.pobierzNazwisko() <
                        b.pobierzNazwisko();
             });
    }

    // Zwraca nazwê grupy (klasy)
    string pobierzNazwe() {
        return nazwa;
    }
};


// Klasa zarz¹dzaj¹ca ca³¹ szko³¹
class Szkola {
private:
    vector<Grupa> grupy;  // Lista wszystkich klas

public:
    // Wczytuje uczniów z pliku i przypisuje ich do odpowiednich klas
    // Parametr nazwaPliku: nazwa pliku wejœciowego
    void wczytaj(string nazwaPliku) {
        ifstream plik(nazwaPliku);

        // Sprawdza, czy plik zosta³ poprawnie otwarty
        if (!plik) {
            cout << "Blad!" << endl;
            return;
        }

        Uczen u;

        // Wczytuje kolejnych uczniów, a¿ do koñca pliku
        while (plik >> ws && !plik.eof()) {
            u.wczytaj(plik);

            // Przerywa, jeœli nie uda³o siê odczytaæ danych
            if (!plik) break;

            // Pobiera klasê aktualnego ucznia
            string nazwa = u.pobierzKlase();

            int i;

            // Szuka grupy o takiej samej nazwie
            for (i = 0; i < grupy.size(); i++) {
                if (grupy[i].pobierzNazwe() == nazwa) {
                    break;
                }
            }

            // Jeœli grupa nie istnieje, tworzy now¹
            if (i == grupy.size()) {
                grupy.push_back(Grupa(nazwa));
            }

            // Dodaje ucznia do odpowiedniej grupy
            grupy[i].dodaj(u);
        }

        plik.close();
    }

    // Sortuje uczniów w ka¿dej klasie oraz same klasy
    void sortuj() {

        // Sortowanie uczniów w poszczególnych klasach
        for (int i = 0; i < grupy.size(); i++) {
            grupy[i].sortuj();
        }

        // Sortowanie klas alfabetycznie wed³ug nazwy
        sort(grupy.begin(), grupy.end(),
             [](Grupa a, Grupa b) {
                 return a.pobierzNazwe() <
                        b.pobierzNazwe();
             });
    }

    // Wyœwietla wszystkie klasy i ich uczniów
    void wypisz() {
        for (int i = 0; i < grupy.size(); i++) {
            grupy[i].wypisz();
        }
    }

    // Zapisuje wszystkich uczniów do wskazanego pliku
    // Parametr nazwaPliku: nazwa pliku wyjœciowego
    void zapisz(string nazwaPliku) {
        ofstream plik(nazwaPliku);

        for (int i = 0; i < grupy.size(); i++) {
            grupy[i].zapisz(plik);
        }

        plik.close();
    }
};


// G³ówna funkcja programu
int main() {
    Szkola szkola;
    szkola.wczytaj("a.txt");
    szkola.sortuj();
    cout << "Uczniowie:" << endl;
    szkola.wypisz();
    szkola.zapisz("b.txt");

    return 0;
}
