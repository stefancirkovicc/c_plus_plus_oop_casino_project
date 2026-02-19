#ifndef KAZINO_H
#define KAZINO_H

#include "PseudoRulet.h"
#include "BlekDzek.h"

class Kazino {
private:
    Igra** igre;
    int br;
    int kap;
    double budzet;

    void prosiri();

public:
    Kazino(double b);
    ~Kazino();

    double getBudzet() const;

    void dodajIgru(Igra* igra);
    void prikaziIgre() const;

    void povecajBalansIgraca(Igrac& ig, double iznos);
    void odaberiIgru(int rbIgre, Igrac& ig);

    Igra* getIgra(int rbIgre);
};

#endif
