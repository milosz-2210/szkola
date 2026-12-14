# Porównywanie danych – C++

## Opis
Program w języku C++ służący do porównywania dwóch zestawów danych zapisanych w pliku tekstowym.

## Funkcjonalności
- Wczytywanie danych z pliku `a.txt`.
- Podział danych na dwa zestawy.
- Wyszukiwanie wspólnych elementów.
- Wyszukiwanie elementów występujących tylko w pierwszym zestawie.
- Wyszukiwanie elementów występujących tylko w drugim zestawie.
- Generowanie raportu w pliku `b.txt`.

## Technologie
- C++
- vector
- fstream
- string

## Pliki
- `a.txt` – plik wejściowy.
- `b.txt` – wygenerowany raport.

## Uruchomienie
Kompilacja:
```bash
g++ main.cpp -o checker
