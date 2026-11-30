
#include <iostream>
using namespace std;

enum Stany {
    IDLE,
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

Stany stan = IDLE;

void pokazStan() {
    switch (stan) {
        case IDLE: cout << "IDLE"; break;
        case MENU: cout << "MENU"; break;
        case POBIERANIE_WODY: cout << "POBIERANIE WODY"; break;
        case PRANIE: cout << "PRANIE"; break;
        case PLUKANIE: cout << "PLUKANIE"; break;
        case WIROWANIE: cout << "WIROWANIE"; break;
        case STOP_WODA: cout << "STOP - POBIERANIE WODY"; break;
        case STOP_PRANIE: cout << "STOP - PRANIE"; break;
        case STOP_PLUKANIE: cout << "STOP - PLUKANIE"; break;
        case STOP_WIROWANIE: cout << "STOP - WIROWANIE"; break;
        case ZAKONCZONE: cout << "ZAKONCZONE"; break;
    }
}

int main() {

    int przycisk;

    while (true) {

        cout << "\n\nAktualny stan: ";
        pokazStan();

        cout << "\n";


        switch (stan) {

            case IDLE:
                cout << "\n1 - START";
                break;

            case MENU:
                cout << "\n1 - START";
                break;

            case POBIERANIE_WODY:
            case PRANIE:
            case PLUKANIE:
            case WIROWANIE:
                cout << "\n2 - STOP";
                cout << "\n4 - Koniec etapu";
                break;

            case STOP_WODA:
            case STOP_PRANIE:
            case STOP_PLUKANIE:
            case STOP_WIROWANIE:
                cout << "\n1 - START";
                cout << "\n3 - RESET";
                break;

            case ZAKONCZONE:
                cout << "\n1 - START";
                break;
        }

        cout << "\n0 - Wyjscie";
        cout << "\nWybor: ";

        cin >> przycisk;

        if (przycisk == 0)
            break;

        switch (stan) {

            case IDLE:
                if (przycisk == 1)
                    stan = MENU;
                break;

            case MENU:
                if (przycisk == 1)
                    stan = POBIERANIE_WODY;
                break;

            case POBIERANIE_WODY:
                if (przycisk == 2)
                    stan = STOP_WODA;
                else if (przycisk == 4)
                    stan = PRANIE;
                break;

            case STOP_WODA:
                if (przycisk == 1)
                    stan = POBIERANIE_WODY;
                else if (przycisk == 3)
                    stan = ZAKONCZONE;
                break;

            case PRANIE:
                if (przycisk == 2)
                    stan = STOP_PRANIE;
                else if (przycisk == 4)
                    stan = PLUKANIE;
                break;

            case STOP_PRANIE:
                if (przycisk == 1)
                    stan = PRANIE;
                else if (przycisk == 3)
                    stan = ZAKONCZONE;
                break;

            case PLUKANIE:
                if (przycisk == 2)
                    stan = STOP_PLUKANIE;
                else if (przycisk == 4)
                    stan = WIROWANIE;
                break;

            case STOP_PLUKANIE:
                if (przycisk == 1)
                    stan = PLUKANIE;
                else if (przycisk == 3)
                    stan = ZAKONCZONE;
                break;

            case WIROWANIE:
                if (przycisk == 2)
                    stan = STOP_WIROWANIE;
                else if (przycisk == 4)
                    stan = ZAKONCZONE;
                break;

            case STOP_WIROWANIE:
                if (przycisk == 1)
                    stan = WIROWANIE;
                else if (przycisk == 3)
                    stan = ZAKONCZONE;
                break;

            case ZAKONCZONE:
                if (przycisk == 1)
                    stan = IDLE;
                break;
        }
    }

    return 0;
}
