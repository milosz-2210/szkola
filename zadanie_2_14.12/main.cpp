
#include <iostream>
#include <string>
#include <iomanip>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>

using namespace std;

class ZlecenieSerwisowe
{
private:
    string numerZlecenia;
    string klient;
    string modelSprzetu;
    bool czyFirma;
    int priorytet;
    double kosztBazowy;

public:
    ZlecenieSerwisowe(string numer, string kli, string model,
                      bool firma, int prio, double koszt)
    {
        numerZlecenia = numer;
        klient = kli;
        modelSprzetu = model;
        czyFirma = firma;
        priorytet = prio;
        kosztBazowy = koszt;
    }

    double obliczKosztKoncowy() const
    {
        double koszt = kosztBazowy;

        if (priorytet == 1)
            koszt = koszt * 1.0;
        else if (priorytet == 2)
            koszt = koszt * 1.2;
        else if (priorytet == 3)
            koszt = koszt * 1.5;

        if (czyFirma == true)
            koszt = koszt * 0.9;

        return koszt;
    }

    void wyswietlInformacje() const
    {
        cout << fixed << setprecision(2);

        cout << "\nNumer zlecenia: " << numerZlecenia << endl;
        cout << "Klient: " << klient << endl;
        cout << "Model sprzetu: " << modelSprzetu << endl;

        if (czyFirma == true)
            cout << "Typ klienta: Firma" << endl;
        else
            cout << "Typ klienta: Osoba prywatna" << endl;

        cout << "Priorytet: " << priorytet << endl;
        cout << "Koszt bazowy: " << kosztBazowy << " zl" << endl;
        cout << "Koszt koncowy: " << obliczKosztKoncowy() << " zl" << endl;
    }

    string pobierzLinieDoRaportu() const
    {
        stringstream raport;

        raport << fixed << setprecision(2);

        raport << numerZlecenia << ";"
               << klient << ";"
               << modelSprzetu << ";"
               << czyFirma << ";"
               << priorytet << ";"
               << kosztBazowy << ";"
               << obliczKosztKoncowy();

        return raport.str();
    }
};


class MenadzerSerwisu
{
private:
    vector<ZlecenieSerwisowe> listaZlecen;
    int licznikZlecen;

public:
    MenadzerSerwisu()
    {
        licznikZlecen = 1;
    }

    void dodajZlecenie(string klient, string model,
                       bool firma, int priorytet, double koszt)
    {
        stringstream numer;

        numer << "ZLEC/2026/"
              << setfill('0') << setw(3) << licznikZlecen;

        ZlecenieSerwisowe noweZlecenie(
            numer.str(), klient, model, firma, priorytet, koszt
        );

        listaZlecen.push_back(noweZlecenie);

        licznikZlecen++;
    }

    void wyswietlWszystkie() const
    {
        if (listaZlecen.empty())
        {
            cout << "Brak zlecen w systemie." << endl;
        }
        else
        {
            for (int i = 0; i < listaZlecen.size(); i++)
            {
                listaZlecen[i].wyswietlInformacje();
            }
        }
    }

    bool zapiszRaportDoPliku() const
    {
        ofstream plik("raport_konsola.txt");

        if (!plik.is_open())
        {
            return false;
        }

        for (int i = 0; i < listaZlecen.size(); i++)
        {
            plik << listaZlecen[i].pobierzLinieDoRaportu() << endl;
        }

        plik.close();

        return true;
    }
};



int main()
{
    MenadzerSerwisu serwis;

    int wybor;

    do
    {
        cout << "\n=== SYSTEM OBSLUGI SERWISU IT (INF.04) ===\n";
        cout << "1. Dodaj nowe zlecenie\n";
        cout << "2. Wyswietl liste zlecen\n";
        cout << "3. Zapisz raport do pliku\n";
        cout << "0. Wyjscie\n";

        cout << "Wybierz opcje: ";
        cin >> wybor;

        while (cin.fail() || wybor < 0 || wybor > 3)
        {
            cin.clear();
            cin.ignore(1000, '\n');

            cout << "Niepoprawna opcja. Wybierz ponownie: ";
            cin >> wybor;
        }

        cin.ignore(1000, '\n');

        switch (wybor)
        {
            case 1:
            {
                string klient;
                string model;

                int firma;
                int priorytet;
                int usluga;

                double koszt = 0;
                double kosztKoncowy;

                cout << "\nPodaj nazwe klienta: ";
                getline(cin, klient);

                cout << "Podaj model sprzetu: ";
                getline(cin, model);

                cout << "Czy klient jest firma? (1 - Tak, 0 - Nie): ";
                cin >> firma;

                while (cin.fail() || firma < 0 || firma > 1)
                {
                    cin.clear();
                    cin.ignore(1000, '\n');

                    cout << "Podaj 1 lub 0: ";
                    cin >> firma;
                }

                cout << "Wybierz priorytet (1 - Standard, 2 - Pilny, 3 - Ekspres): ";
                cin >> priorytet;

                while (cin.fail() || priorytet < 1 || priorytet > 3)
                {
                    cin.clear();
                    cin.ignore(1000, '\n');

                    cout << "Podaj priorytet od 1 do 3: ";
                    cin >> priorytet;
                }

                cout << "\nWybierz uslugi (wpisz 0 aby zakonczyc):\n";
                cout << "[1] Czyszczenie chlodzenia - 80 zl\n";
                cout << "[2] Instalacja systemu - 120 zl\n";
                cout << "[3] Odzyskiwanie danych - 200 zl\n";
                cout << "[4] Diagnostyka - 50 zl\n";

                bool wybranoUsluge = false;

                while (true)
                {
                    cout << "Wybor: ";
                    cin >> usluga;

                    while (cin.fail() || usluga < 0 || usluga > 4)
                    {
                        cin.clear();
                        cin.ignore(1000, '\n');

                        cout << "Podaj numer od 0 do 4: ";
                        cin >> usluga;
                    }

                    if (usluga == 0)
                    {
                        if (wybranoUsluge == true)
                            break;
                        else
                            cout << "Musisz wybrac przynajmniej jedna usluge!\n";
                    }
                    else if (usluga == 1)
                    {
                        koszt = koszt + 80;
                        wybranoUsluge = true;
                    }
                    else if (usluga == 2)
                    {
                        koszt = koszt + 120;
                        wybranoUsluge = true;
                    }
                    else if (usluga == 3)
                    {
                        koszt = koszt + 200;
                        wybranoUsluge = true;
                    }
                    else if (usluga == 4)
                    {
                        koszt = koszt + 50;
                        wybranoUsluge = true;
                    }
                }

                kosztKoncowy = koszt;

                if (priorytet == 1)
                    kosztKoncowy = kosztKoncowy * 1.0;
                else if (priorytet == 2)
                    kosztKoncowy = kosztKoncowy * 1.2;
                else if (priorytet == 3)
                    kosztKoncowy = kosztKoncowy * 1.5;

                if (firma == 1)
                    kosztKoncowy = kosztKoncowy * 0.9;

                serwis.dodajZlecenie(klient, model, firma, priorytet, koszt);

                cout << fixed << setprecision(2);
                cout << "\nDodano zlecenie!\n";
                cout << "Koszt koncowy po rabacie: " << kosztKoncowy << " zl\n";

                cin.ignore(1000, '\n');

                break;
            }

            case 2:
            {
                cout << "\n=== LISTA ZLECEN ===\n";
                serwis.wyswietlWszystkie();
                break;
            }

            case 3:
            {
                if (serwis.zapiszRaportDoPliku())
                    cout << "Raport zapisano poprawnie.\n";
                else
                    cout << "Blad zapisu raportu.\n";

                break;
            }

            case 0:
            {
                cout << "Koniec programu.\n";
                break;
            }
        }

    } while (wybor != 0);

    return 0;
}

