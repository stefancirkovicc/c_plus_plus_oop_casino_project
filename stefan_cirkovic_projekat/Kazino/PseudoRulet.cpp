#include "PseudoRulet.h"

PseudoRulet::PseudoRulet(const char* n) : Igra(n) {
    pBudzet = NULL;
    resetuj();
}

void PseudoRulet::resetuj() {
    ishod = 0;
    for (int i = 0; i < 36; i++) brojevi[i] = false;
    boja = 'r';
    parni = false;
}

void PseudoRulet::generisiIshod() {
    ishod = rand() % 37;
}

bool PseudoRulet::jeParanPoIshodu() const {
    if (ishod == 0) return false;
    return (ishod % 2 == 0);
}

bool PseudoRulet::jeCrvenaPoIshodu() const {
    if (ishod == 0) return false;
    if (ishod >= 1 && ishod <= 10) return (ishod % 2 == 1);
    if (ishod >= 11 && ishod <= 18) return (ishod % 2 == 0);
    if (ishod >= 19 && ishod <= 28) return (ishod % 2 == 1);
    return (ishod % 2 == 0);
}

void PseudoRulet::postaviBudzet(double& budzetKazina) {
    pBudzet = &budzetKazina;
}

int PseudoRulet::getIshod() const { return ishod; }
char PseudoRulet::getBoja() const { return boja; }
bool PseudoRulet::getParni() const { return parni; }

bool PseudoRulet::getBroj(int broj) const {
    if (broj < 1 || broj > 36) throw NeispravanBroj("Broj mora biti u opsegu 1-36!");
    return brojevi[broj - 1];
}

void PseudoRulet::setBoja(char b) {
    if (!(b == 'r' || b == 'c')) throw NeispravnaBoja("Boja mora biti 'r' ili 'c'!");
    boja = b;
}

void PseudoRulet::setParni(bool p) {
    parni = p;
}

void PseudoRulet::setBroj(int broj, bool vrednost) {
    if (broj < 1 || broj > 36) throw NeispravanBroj("Broj mora biti u opsegu 1-36!");
    brojevi[broj - 1] = vrednost;
}

PseudoRulet& PseudoRulet::operator+=(int broj) {
    if (broj < 1 || broj > 36) throw NeispravanBroj("Broj mora biti u opsegu 1-36!");
    brojevi[broj - 1] = true;
    return *this;
}

bool& PseudoRulet::operator[](int broj) {
    if (broj < 1 || broj > 36) throw NeispravanBroj("Broj mora biti u opsegu 1-36!");
    return brojevi[broj - 1];
}

PseudoRulet& PseudoRulet::operator*=(char b) {
    if (!(b == 'r' || b == 'c')) throw NeispravnaBoja("Boja mora biti 'r' ili 'c'!");
    boja = b;
    return *this;
}

PseudoRulet& PseudoRulet::operator/=(int dummy) {
    (void)dummy;
    parni = true;
    return *this;
}

PseudoRulet& PseudoRulet::operator-=(int dummy) {
    (void)dummy;
    parni = false;
    return *this;
}

void PseudoRulet::operator+(Igrac& ig) {
    if (pBudzet == NULL) throw NedovoljanBudzet("Budzet nije postavljen!");

    int pogodak = 0;
    int promasaj = 0;

    for (int i = 0; i < 36; i++) {
        if (brojevi[i]) {
            int brn = i + 1;
            if (brn == ishod) pogodak++;
            else promasaj++;
        }
    }

    if (ishod == 0) {
        promasaj++;
    }
    else {
        bool stvarnoCrven = jeCrvenaPoIshodu();
        if ((boja == 'r' && stvarnoCrven) || (boja == 'c' && !stvarnoCrven)) pogodak++;
        else promasaj++;
    }

    if (parni) {
        if (jeParanPoIshodu()) pogodak++;
        else promasaj++;
    }

    double promena = (double)pogodak - (double)promasaj;
    promeniBalans(ig, promena, *pBudzet);

    Skor* s = new Skor(promena, ig);
    (*this) += s;
}

void PseudoRulet::zapocniIgru(Igrac& ig, double& budzetKazina) {
    resetuj();
    postaviBudzet(budzetKazina);

    int x;
    cout << "\n--- PSEUDORULET ---\n";
    cout << "Unesi brojeve 1-36 (0 prekid unosa):\n";
    while (true) {
        cout << "Broj: ";
        cin >> x;
        if (!cin) throw NeispravanUnos("Neispravan unos broja!");
        if (x == 0) break;
        (*this) += x;
    }

    char b;
    cout << "Unesi boju ('r' crvena, 'c' crna): ";
    cin >> b;
    (*this) *= b;

    int p;
    cout << "Parni brojevi? (1=da, 0=ne): ";
    cin >> p;
    if (!cin) throw NeispravanUnos("Neispravan unos!");
    if (p == 1) (*this) /= 1;
    else (*this) -= 1;

    int br;
    int val;
    cout << "Unesi broj za operator[] (1-36 ili 0 preskoci): ";
    cin >> br;
    if (!cin) throw NeispravanUnos("Neispravan unos!");
    if (br != 0) {
        cout << "Stavi 1 (postavi) ili 0 (ponisti): ";
        cin >> val;
        if (!cin) throw NeispravanUnos("Neispravan unos!");
        (*this)[br] = (val != 0);
    }

    generisiIshod();

    cout << "Ishod: " << ishod
        << " | " << (jeCrvenaPoIshodu() ? "CRVENO" : "CRNO/0")
        << " | " << (jeParanPoIshodu() ? "PARNI" : "NEPARNI/0")
        << "\n";

    (*this) + ig;
}
