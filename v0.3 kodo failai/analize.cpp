#include "analize.h"
#include "studentas.h"
#include "ivestis.h"
#include "isvestis.h"
#include "kategorijos.h"
#include "timer.h"
#include "lentele.h"
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>

using namespace std;

void spartosAnalize() {
    const int dydziai[] = {1000, 10000, 100000, 1000000, 10000000};
    cout << "\n### Spartos analize (laikas sekundemis)\n";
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
        auto pagalBala = [](const studentas &a, const studentas &b) {
            return a.galutinisVid < b.galutinisVid;
        };
        sort(k.vargsiukai.begin(), k.vargsiukai.end(), pagalBala);
        sort(k.kietiakiai.begin(), k.kietiakiai.end(), pagalBala);
        double rusiavimas = t.elapsed();
        t.reset();
        irasytiIFaila(k.vargsiukai, "vargsiukai" + to_string(n) + ".txt");
        irasytiIFaila(k.kietiakiai, "kietiakiai" + to_string(n) + ".txt");
        double isvedimas = t.elapsed();
        lenteleEilute(n, nuskaitymas, dalinimas, rusiavimas, isvedimas);
    }
}
