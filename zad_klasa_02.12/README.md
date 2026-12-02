System zarządzania uczniami
Opis programu

Program napisany w języku C++ służy do wczytywania danych uczniów z pliku, przypisywania ich do odpowiednich klas, sortowania oraz zapisywania wyników.

Funkcjonalności
Wczytywanie danych z pliku a.txt.
Grupowanie uczniów według klas.
Sortowanie uczniów alfabetycznie według nazwisk.
Sortowanie klas według nazw.
Wyświetlanie danych w konsoli.
Zapisywanie wyników do pliku b.txt.
Struktura programu

Program składa się z trzech klas:

Uczen – przechowuje dane ucznia (imię, nazwisko, klasa, numer).
Grupa – przechowuje uczniów należących do jednej klasy.
Szkola – zarządza wszystkimi klasami i uczniami.
Format pliku wejściowego

Dane w pliku a.txt powinny być zapisane w następujący sposób:

text
Jan Kowalski 1A 1
Anna Nowak 1B 2
Piotr Wisniewski 1A 3


Każdy uczeń powinien znajdować się w osobnym wierszu.

Uruchomienie programu

Kompilacja:

bash
g++ main.cpp -o szkola


Uruchomienie:

bash
./szkola


Program wyświetla posortowanych uczniów w konsoli i zapisuje ich dane do pliku b.txt.

Wykorzystane biblioteki
iostream
fstream
vector
string
algorithm
