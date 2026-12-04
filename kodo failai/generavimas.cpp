#include "generavimas.h"
#include "timer.h"
#include <iostream>
#include <fstream>
#include <string>
#include <random>
#include <filesystem>

using namespace std;

static const unsigned SEKLA = 42;

static const int DYDZIAI[] = {1000, 10000, 100000, 1000000, 10000000};

static string failoVardas(int kiekis) {
    return "studentai" + to_string(kiekis) + ".txt";
}

void generuotiFaila(int kiekis) {
    Timer t;
    mt19937 gen(SEKLA); 
    ofstream out(failoVardas(kiekis));
    out << "Vardas Pavarde ND1 ND2 ND3 ND4 ND5 Egz.\n";
    for (int i = 1; i <= kiekis; i++) {
        out << "Vardas" << i << " Pavarde" << i;
        for (int j = 0; j < 6; j++) {
            out << " " << gen() % 10 + 1;
        }
        out << "\n";
    }
    out.close();
    cout << "Sukurtas failas su " << kiekis << " irasu per " << t.elapsed() << " s.\n";
}

void generuotiVisusFailus() {
    int rasta = 0;
    for (int n : DYDZIAI)
        if (filesystem::exists(failoVardas(n))) rasta++;

    bool perrasyti = true;
    if (rasta > 0) {
        cout << "Rasta jau sugeneruotu failu: " << rasta << " is " << 5 << ".\n";
        cout << "1 - Naudoti esamus (sugeneruoti tik trukstamus)\n";
        cout << "2 - Sugeneruoti visus is naujo\n";
        cout << "Pasirinkimas: ";
        int p;
        cin >> p;
        cin.ignore();
        perrasyti = (p == 2);
    }
    for (int n : DYDZIAI) {
        if (!perrasyti && filesystem::exists(failoVardas(n))) {
            cout << "Paliktas esamas failas " << failoVardas(n) << "\n";
            continue;
        }
        generuotiFaila(n);
    }
}
