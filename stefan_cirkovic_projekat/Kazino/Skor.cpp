#include "Skor.h"

Skor::Skor(const Skor& s) : rezultat(s.rezultat), igrac(s.igrac) {}

Skor& Skor::operator=(const Skor& s) {
    if (this != &s) {
        rezultat = s.rezultat;
        igrac = s.igrac;
    }
    return *this;
}

Skor::Skor() : rezultat(0), igrac() {}
Skor::Skor(double r, const Igrac& ig) : rezultat(r), igrac(ig) {}

double Skor::getRezultat() const { return rezultat; }
const Igrac& Skor::getIgrac() const { return igrac; }

void Skor::setRezultat(double r) { rezultat = r; }
void Skor::setIgrac(const Igrac& ig) { igrac = ig; }

ostream& operator<<(ostream& out, const Skor& s) {
    out << s.igrac << " | Rezultat=" << fixed << setprecision(2) << s.rezultat;
    return out;
}
