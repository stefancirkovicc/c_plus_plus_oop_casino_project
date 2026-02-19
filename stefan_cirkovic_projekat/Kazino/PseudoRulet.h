#ifndef PSEUDORULET_H
#define PSEUDORULET_H

#include "Igra.h"

class PseudoRulet : public Igra {
private:
    int ishod;
    bool brojevi[36];
    char boja;
    bool parni;

    double* pBudzet;

    void resetuj();
    void generisiIshod();
    bool jeParanPoIshodu() const;
    bool jeCrvenaPoIshodu() const;

public:
    PseudoRulet(const char* n = "PseudoRulet");

    using Igra::operator+=;

    void postaviBudzet(double& budzetKazina);

    int getIshod() const;
    char getBoja() const;
    bool getParni() const;

    bool getBroj(int broj) const;
    void setBoja(char b);
    void setParni(bool p);
    void setBroj(int broj, bool vrednost);

    PseudoRulet& operator+=(int broj);
    bool& operator[](int broj);
    PseudoRulet& operator*=(char b);
    PseudoRulet& operator/=(int dummy);
    PseudoRulet& operator-=(int dummy);

    void operator+(Igrac& ig);

    void zapocniIgru(Igrac& ig, double& budzetKazina);
};

#endif
