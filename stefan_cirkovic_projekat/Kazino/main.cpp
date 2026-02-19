#include "Kazino.h"

void ispisiMeni() {
    cout << "\n===== MENI KAZINA =====\n";
    cout << "1) Prikazi listu igara\n";
    cout << "2) Odaberi igru (igraj)\n";
    cout << "3) Prikazi budzet kazina\n";
    cout << "4) Povecaj balans igraca\n";
    cout << "5) Prikazi skorove igre (tabela)\n";
    cout << "6) Sortiraj skorove rastuce (po rezultatu)\n";
    cout << "7) Sortiraj skorove opadajuce (po rezultatu)\n";
    cout << "0) Izlaz\n";
    cout << "=======================\n";
    cout << "Izbor: ";
}

int main() {
    srand((unsigned)time(0));

    try {
        Kazino kazino(2000);
        kazino.dodajIgru(new PseudoRulet("PseudoRulet"));
        kazino.dodajIgru(new BlekDzek("BlekDzek"));

        Igrac igrac;
        cout << "Unos igraca:\n";
        cin >> igrac;

        int izbor;
        while (true) {
            try {
                ispisiMeni();
                cin >> izbor;
                if (!cin) throw NeispravanUnos("Neispravan unos u meniju!");

                if (izbor == 0) break;

                if (izbor == 1) {
                    kazino.prikaziIgre();
                }
                else if (izbor == 2) {
                    kazino.prikaziIgre();
                    cout << "RB igre: ";
                    int rb;
                    cin >> rb;
                    if (!cin) throw NeispravanUnos("Neispravan RB!");
                    kazino.odaberiIgru(rb, igrac);
                }
                else if (izbor == 3) {
                    cout << "Budzet kazina: " << fixed << setprecision(2) << kazino.getBudzet() << "\n";
                }
                else if (izbor == 4) {
                    double iznos;
                    cout << "Iznos: ";
                    cin >> iznos;
                    if (!cin) throw NeispravanUnos("Neispravan unos iznosa!");
                    kazino.povecajBalansIgraca(igrac, iznos);
                }
                else if (izbor == 5) {
                    kazino.prikaziIgre();
                    cout << "RB igre: ";
                    int rb;
                    cin >> rb;
                    if (!cin) throw NeispravanUnos("Neispravan RB!");
                    cout << *(kazino.getIgra(rb));
                }
                else if (izbor == 6) {
                    kazino.prikaziIgre();
                    cout << "RB igre: ";
                    int rb;
                    cin >> rb;
                    if (!cin) throw NeispravanUnos("Neispravan RB!");
                    kazino.getIgra(rb)->sortirajRastuce();
                }
                else if (izbor == 7) {
                    kazino.prikaziIgre();
                    cout << "RB igre: ";
                    int rb;
                    cin >> rb;
                    if (!cin) throw NeispravanUnos("Neispravan RB!");
                    kazino.getIgra(rb)->sortirajOpadajuce();
                }
                else {
                    throw NeispravanUnos("Nepostojeca opcija menija!");
                }
            }
            catch (const exception& e) {
                cout << "IZUZETAK " << e.what() << "\n";
                cin.clear();
                cin.ignore(10000, '\n');
            }
        }
    }
    catch (const exception& e) {
        cout << "FATAL " << e.what() << "\n";
    }

    return 0;
}
