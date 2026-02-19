#include "Igra.h"

Igra::Igra(const char* n) {
    strncpy(naziv, n, 30);
    naziv[30] = '\0';
    lista = NULL;
    br = 0;
    kap = 0;
}

Igra::~Igra() {
    for (int i = 0; i < br; i++) delete lista[i];
    delete[] lista;
}

void Igra::prosiri() {
    int noviKap = (kap == 0) ? 5 : kap * 2;
    Skor** nova = new Skor * [noviKap];
    for (int i = 0; i < noviKap; i++) nova[i] = NULL;

    for (int i = 0; i < br; i++) nova[i] = lista[i];

    delete[] lista;
    lista = nova;
    kap = noviKap;
}

const char* Igra::getNaziv() const { return naziv; }
Skor** Igra::getListaSkorova() const { return lista; }
int Igra::getBrojSkorova() const { return br; }

Igra& Igra::operator+=(Skor* s) {
    if (s == NULL) return *this;
    if (br >= kap) prosiri();
    lista[br] = s;
    br++;
    return *this;
}

const Skor* Igra::operator-(double trazeni) const {
    for (int i = 0; i < br; i++) {
        if (lista[i] != NULL && lista[i]->getRezultat() == trazeni) return lista[i];
    }
    throw SkorNijePronadjen("Skor sa trazenom vrednoscu nije pronadjen!");
}

void Igra::sortirajRastuce() {
    for (int i = 0; i < br - 1; i++) {
        for (int j = i + 1; j < br; j++) {
            if (lista[i]->getRezultat() > lista[j]->getRezultat()) {
                Skor* t = lista[i];
                lista[i] = lista[j];
                lista[j] = t;
            }
        }
    }
}

void Igra::sortirajOpadajuce() {
    for (int i = 0; i < br - 1; i++) {
        for (int j = i + 1; j < br; j++) {
            if (lista[i]->getRezultat() < lista[j]->getRezultat()) {
                Skor* t = lista[i];
                lista[i] = lista[j];
                lista[j] = t;
            }
        }
    }
}

void Igra::promeniBalans(Igrac& ig, double vrednost, double& budzetKazina) {
    if (vrednost > 0) {
        if (budzetKazina < vrednost) throw NedovoljanBudzet("Kazino nema dovoljno budzeta!");
        ig.setBalans(ig.getBalans() + vrednost);
        budzetKazina -= vrednost;
    }
    else if (vrednost < 0) {
        double minus = -vrednost;
        if (ig.getBalans() < minus) throw NedovoljanBalans("Igrac nema dovoljno balansa!");
        ig.setBalans(ig.getBalans() - minus);
        budzetKazina += minus;
    }
}

ostream& operator<<(ostream& out, const Igra& igra) {
    out << "\nIGRA: " << igra.naziv << "\n";
    out << "Broj skorova: " << igra.br << "\n";

    out << "--------------------------------------------------------------\n";
    out << left << setw(6) << "RB"
        << setw(6) << "ID"
        << setw(26) << "IME"
        << setw(14) << "BALANS"
        << setw(10) << "SKOR" << "\n";
    out << "--------------------------------------------------------------\n";

    for (int i = 0; i < igra.br; i++) {
        const Igrac& p = igra.lista[i]->getIgrac();
        out << left << setw(6) << (i + 1)
            << setw(6) << p.getId()
            << setw(26) << p.getIme()
            << setw(14) << fixed << setprecision(2) << p.getBalans()
            << setw(10) << fixed << setprecision(2) << igra.lista[i]->getRezultat()
            << "\n";
    }

    out << "--------------------------------------------------------------\n";
    return out;
}
