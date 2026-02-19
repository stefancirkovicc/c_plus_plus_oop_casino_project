#ifndef IGRA_H
#define IGRA_H

#include "Skor.h"
#include "Greske.h"

class Igra {
protected:
    char naziv[31];
    Skor** lista;
    int br;
    int kap;

    void prosiri();

public:
    Igra(const char* n = "Igra");
    virtual ~Igra();

    const char* getNaziv() const;
    Skor** getListaSkorova() const;
    int getBrojSkorova() const;

    Igra& operator+=(Skor* s);
    const Skor* operator-(double trazeni) const;

    void sortirajRastuce();
    void sortirajOpadajuce();

    void promeniBalans(Igrac& ig, double vrednost, double& budzetKazina);

    virtual void zapocniIgru(Igrac& ig, double& budzetKazina) = 0;

    friend ostream& operator<<(ostream& out, const Igra& igra);
};

#endif
