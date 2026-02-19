#ifndef IGRAC_H
#define IGRAC_H

#include "Greske.h"

class Igrac {
private:
    static int sledeciID;
    int id;
    char ime[81];
    double balans;

public:
    Igrac(const char* _ime = "Nepoznat", double _balans = 0);
    Igrac(const Igrac& other);
    Igrac& operator=(const Igrac& other);

    int getId() const;
    const char* getIme() const;
    double getBalans() const;
    void setBalans(double b);

    friend istream& operator>>(istream& in, Igrac& ig);
    friend ostream& operator<<(ostream& out, const Igrac& ig);
};

#endif
