#include "Igrac.h"

int Igrac::sledeciID = 0;

Igrac::Igrac(const char* _ime, double _balans) {
    id = ++sledeciID;
    strncpy(ime, _ime, 80);
    ime[80] = '\0';
    balans = _balans;
}

Igrac::Igrac(const Igrac& other) {
    id = ++sledeciID;
    strcpy(ime, other.ime);
    balans = other.balans;
}

Igrac& Igrac::operator=(const Igrac& other) {
    if (this != &other) {
        strcpy(ime, other.ime);
        balans = other.balans;
    }
    return *this;
}

int Igrac::getId() const { return id; }
const char* Igrac::getIme() const { return ime; }
double Igrac::getBalans() const { return balans; }
void Igrac::setBalans(double b) { balans = b; }

istream& operator>>(istream& in, Igrac& ig) {
    cout << "Unesi ime igraca (max 80): ";
    in >> ws;
    in.getline(ig.ime, 81);

    cout << "Unesi balans igraca: ";
    in >> ig.balans;
    if (!in) throw NeispravanUnos("Neispravan unos balansa!");

    return in;
}

ostream& operator<<(ostream& out, const Igrac& ig) {
    out << "Igrac: ID=" << ig.id
        << ", Ime=\"" << ig.ime
        << "\", Balans=" << fixed << setprecision(2) << ig.balans;
    return out;
}
