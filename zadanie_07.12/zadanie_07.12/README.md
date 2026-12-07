Lista uczniów – aplikacja WPF
Opis projektu
Program służy do wyświetlania i sortowania uczniów według klas. Dane uczniów są pobierane z pliku tekstowego a.txt, a następnie wyświetlane w odpowiednich zakładkach aplikacji.

Po kliknięciu przycisku „Sortuj” uczniowie zostają posortowani alfabetycznie według nazwisk w obrębie klas. Wyniki są zapisywane do pliku b.txt.

Funkcje programu
Wczytywanie danych uczniów z pliku a.txt.
Wyświetlanie uczniów w osobnych zakładkach.
Podział uczniów na klasy:
2blo
2me
3alo
4blo
4tp
Sortowanie uczniów według klasy i nazwiska.
Zapisywanie posortowanych danych do pliku b.txt.
Działanie programu
Po uruchomieniu programu dane są wczytywane z pliku a.txt.
Uczniowie zostają wyświetleni w odpowiednich zakładkach.
Użytkownik może wybrać zakładkę z interesującą go klasą.
Po kliknięciu przycisku „Sortuj” uczniowie są sortowani według klasy i nazwiska.
Posortowane dane zostają wyświetlone w tabelach i zapisane do pliku b.txt.
Najważniejsze elementy kodu
File.ReadAllLines() – odczytuje wszystkie linie z pliku tekstowego.
File.WriteAllLines() – zapisuje dane do pliku tekstowego.
File.Exists() – sprawdza, czy plik istnieje.
Split() – dzieli linię tekstu na poszczególne elementy.
OrderBy() – sortuje uczniów według klasy.
ThenBy() – sortuje uczniów według nazwiska.
Where() – wybiera uczniów należących do konkretnej klasy.
ItemsSource – przekazuje dane do tabeli DataGrid.
Cel projektu
Celem projektu było przeniesienie programu napisanego w C++ do języka C# z wykorzystaniem technologii WPF oraz stworzenie graficznego interfejsu umożliwiającego wygodne przeglądanie i sortowanie uczniów.
