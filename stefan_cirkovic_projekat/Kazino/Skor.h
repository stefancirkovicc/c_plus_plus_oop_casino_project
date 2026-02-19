#ifndef SKOR_H
#define SKOR_H

#include "Igrac.h"

class Skor {
private:
    double rezultat;
    Igrac igrac;

    Skor(const Skor& s);
    Skor& operator=(const Skor& s);

public:
    Skor();
    Skor(double r, const Igrac& ig);

    double getRezultat() const;
    const Igrac& getIgrac() const;

    void setRezultat(double r);
    void setIgrac(const Igrac& ig);

    friend ostream& operator<<(ostream& out, const Skor& s);
};

#endif
