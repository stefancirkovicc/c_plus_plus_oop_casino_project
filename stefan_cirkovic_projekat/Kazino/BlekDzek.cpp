#include "BlekDzek.h"

BlekDzek::BlekDzek(const char* n) : Igra(n) {
    resetuj();
}

void BlekDzek::resetuj() {
    int k = 0;
    for (int v = 1; v <= 13; v++) {
        for (int i = 0; i < 4; i++) {
            spil[k] = v;
            k++;
        }
    }

    for (int i = 51; i > 0; i--) {
        int j = rand() % (i + 1);
        int t = spil[i];
        spil[i] = spil[j];
        spil[j] = t;
    }

    for (int i = 0; i < 9; i++) ruka[i] = 0;
}

int BlekDzek::slucajnaKarta() {
    return 1 + rand() % 13;
}

int BlekDzek::rezultatRuke() const {
    int suma = 0;
    int asovi = 0;

    for (int i = 0; i < 9; i++) {
        int karta = ruka[i];
        if (karta == 0) continue;

        if (karta >= 2 && karta <= 10) suma += karta;
        else if (karta >= 11 && karta <= 13) suma += 10;
        else if (karta == 1) asovi++;
    }

    for (int i = 0; i < asovi; i++) {
        if (suma > 10) suma += 1;
        else suma += 11;
    }

    return suma;
}

int BlekDzek::izvuciKartu() {
    int idx = -1;

    for (int pok = 0; pok < 200; pok++) {
        int r = rand() % 52;
        if (spil[r] != 0) { idx = r; break; }
    }

    if (idx == -1) {
        for (int i = 0; i < 52; i++) {
            if (spil[i] != 0) { idx = i; break; }
        }
    }

    int karta;
    if (idx == -1) {
        karta = slucajnaKarta();
    }
    else {
        karta = spil[idx];
        spil[idx] = 0;
    }

    for (int i = 0; i < 9; i++) {
        if (ruka[i] == 0) {
            ruka[i] = karta;
            break;
        }
    }

    return rezultatRuke();
}

int BlekDzek::getKartaIzSpila(int i) const {
    if (i < 0 || i >= 52) throw NeispravanUnos("Indeks spila van opsega!");
    return spil[i];
}

int BlekDzek::getKartaIzRuke(int i) const {
    if (i < 0 || i >= 9) throw NeispravanUnos("Indeks ruke van opsega!");
    return ruka[i];
}

int BlekDzek::getRezultat() const {
    return rezultatRuke();
}

void BlekDzek::zapocniIgru(Igrac& ig, double& budzetKazina) {
    resetuj();

    cout << "\n--- BLEKDZEK ---\n";
    cout << "1 - izvuci kartu\n";
    cout << "2 - prekini igru\n";

    int rez = 0;

    while (true) {
        rez = rezultatRuke();
        cout << "Trenutni rezultat: " << rez << "\n";
        cout << "Izbor: ";

        int opc;
        cin >> opc;
        if (!cin) throw NeispravanUnos("Neispravan unos opcije!");

        if (opc == 1) {
            rez = izvuciKartu();

            if (rez > 21) {
                promeniBalans(ig, -3, budzetKazina);

                Skor* s = new Skor((double)rez, ig);
                (*this) += s;
                return;
            }
        }
        else if (opc == 2) {
            int gen = 15 + rand() % 11;
            cout << "Generisan broj: " << gen << "\n";

            if (gen > rez && gen >= 15 && gen <= 21) {
                promeniBalans(ig, -3, budzetKazina);
            }
            else {
                rez += 3;
                promeniBalans(ig, +3, budzetKazina);
            }

            Skor* s = new Skor((double)rez, ig);
            (*this) += s;
            return;
        }
        else {
            throw NeispravanUnos("Nepostojeca opcija!");
        }
    }
}
