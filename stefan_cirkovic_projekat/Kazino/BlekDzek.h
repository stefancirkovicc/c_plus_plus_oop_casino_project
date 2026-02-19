#ifndef BLEKDZEK_H
#define BLEKDZEK_H

#include "Igra.h"

class BlekDzek : public Igra {
private:
    int spil[52];
    int ruka[9];

    void resetuj();
    int slucajnaKarta();
    int rezultatRuke() const;
    int izvuciKartu();

public:
    BlekDzek(const char* n = "BlekDzek");

    int getKartaIzSpila(int i) const;
    int getKartaIzRuke(int i) const;
    int getRezultat() const;

    void zapocniIgru(Igrac& ig, double& budzetKazina);
};

#endif
