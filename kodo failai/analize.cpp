#include "analize.h"
#include "studentas.h"
#include "ivestis.h"
#include "isvestis.h"
#include "kategorijos.h"
#include "timer.h"
#include "lentele.h"
#include "rusiavimas.h"
#include "build_info.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

void spartosAnalize() {
    const int dydziai[] = {1000, 10000, 100000, 1000000, 10000000};
    perspetiJeiNeOptimizuota();
    pasirinktiRusiavima();
    cout << "\n### Spartos analize (laikas sekundemis, rusiavimas: "
         << rusiavimoPavadinimas(dabartinisRusiavimas()) << ")\n";
    lenteleAntraste();
    for (int n : dydziai) {
        string failas = "studentai" + to_string(n) + ".txt";
        vector<studentas> s;
        Timer t;
        if (!nuskaitytiFaila(failas, s)) {
            lenteleKlaida(n);
            continue;
        }
        double nuskaitymas = t.elapsed();
        t.reset();
        Kategorijos k = dalintiStudentus(s);
        double dalinimas = t.elapsed();
        t.reset();
        rusiuotiPagalPasirinkima(k.vargsiukai);
        rusiuotiPagalPasirinkima(k.kietiakiai);
        double rusiavimas = t.elapsed();
        t.reset();
        irasytiIFaila(k.vargsiukai, "vargsiukai" + to_string(n) + ".txt");
        irasytiIFaila(k.kietiakiai, "kietiakiai" + to_string(n) + ".txt");
        double isvedimas = t.elapsed();
        lenteleEilute(n, nuskaitymas, dalinimas, rusiavimas, isvedimas);
    }
}
