#ifndef GRESKE_H
#define GRESKE_H

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <iomanip>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <exception>

using namespace std;

class Greska : public exception {
protected:
    char poruka[200];
public:
    Greska(const char* p) {
        strncpy(poruka, p, 199);
        poruka[199] = '\0';
    }

    const char* what() const throw() { return poruka; }
};

class NeispravanUnos : public Greska { public: NeispravanUnos(const char* p) : Greska(p) {} };
class NeispravanBroj : public Greska { public: NeispravanBroj(const char* p) : Greska(p) {} };
class NeispravnaBoja : public Greska { public: NeispravnaBoja(const char* p) : Greska(p) {} };
class NedovoljanBalans : public Greska { public: NedovoljanBalans(const char* p) : Greska(p) {} };
class NedovoljanBudzet : public Greska { public: NedovoljanBudzet(const char* p) : Greska(p) {} };
class SkorNijePronadjen : public Greska { public: SkorNijePronadjen(const char* p) : Greska(p) {} };
class NeispunjenUslovZaIgru : public Greska { public: NeispunjenUslovZaIgru(const char* p) : Greska(p) {} };

#endif
