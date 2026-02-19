#include "Kazino.h"

Kazino::Kazino(double b) {
    igre = NULL;
    br = 0;
    kap = 0;
    budzet = b;
}

Kazino::~Kazino() {
    for (int i = 0; i < br; i++) delete igre[i];
    delete[] igre;
}

void Kazino::prosiri() {
    int noviKap = (kap == 0) ? 5 : kap * 2;
    Igra** nova = new Igra * [noviKap];
    for (int i = 0; i < noviKap; i++) nova[i] = NULL;

    for (int i = 0; i < br; i++) nova[i] = igre[i];

    delete[] igre;
    igre = nova;
    kap = noviKap;
}

double Kazino::getBudzet() const { return budzet; }

void Kazino::dodajIgru(Igra* igra) {
    if (igra == NULL) return;
    if (br >= kap) prosiri();
    igre[br] = igra;
    br++;
}

void Kazino::prikaziIgre() const {
    for (int i = 0; i < br; i++) {
        cout << (i + 1) << ") " << igre[i]->getNaziv() << "\n";
    }
}

void Kazino::povecajBalansIgraca(Igrac& ig, double iznos) {
    if (iznos <= 0) throw NeispravanUnos("Iznos mora biti pozitivan!");
    if (budzet < iznos) throw NedovoljanBudzet("Kazino nema dovoljno budzeta!");
    ig.setBalans(ig.getBalans() + iznos);
    budzet -= iznos;
}

void Kazino::odaberiIgru(int rbIgre, Igrac& ig) {
    if (budzet <= 500) throw NeispunjenUslovZaIgru("Budzet kazina mora biti veci od 500!");
    if (ig.getBalans() <= 10) throw NeispunjenUslovZaIgru("Balans igraca mora biti veci od 10!");

    if (rbIgre < 1 || rbIgre > br) throw NeispravanUnos("Nepostojeci redni broj igre!");
    igre[rbIgre - 1]->zapocniIgru(ig, budzet);
}

Igra* Kazino::getIgra(int rbIgre) {
    if (rbIgre < 1 || rbIgre > br) throw NeispravanUnos("Nepostojeci redni broj igre!");
    return igre[rbIgre - 1];
}
