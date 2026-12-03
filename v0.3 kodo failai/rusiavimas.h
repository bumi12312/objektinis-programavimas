#ifndef RUSIAVIMAS_H
#define RUSIAVIMAS_H

#include <algorithm>
#include <iostream>
#include <limits>
#include <list>
#include <string>
#include <vector>
#include "studentas.h"

enum class Rusiavimas { Vardas = 1, Pavarde = 2, Balas = 3 };

inline Rusiavimas &dabartinisRusiavimas() {
    static Rusiavimas r = Rusiavimas::Balas;
    return r;
}

inline std::string rusiavimoPavadinimas(Rusiavimas r) {
    switch (r) {
        case Rusiavimas::Vardas:  return "pagal varda";
        case Rusiavimas::Pavarde: return "pagal pavarde";
        default:                  return "pagal galutini bala";
    }
}

inline bool maziauPagalBala(const studentas &a, const studentas &b) {
    return a.galutinisVid < b.galutinisVid;
}
inline bool maziauPagalVarda(const studentas &a, const studentas &b) {
    if (a.vardas != b.vardas) return a.vardas < b.vardas;
    if (a.pavarde != b.pavarde) return a.pavarde < b.pavarde;
    return a.galutinisVid < b.galutinisVid;
}
inline bool maziauPagalPavarde(const studentas &a, const studentas &b) {
    if (a.pavarde != b.pavarde) return a.pavarde < b.pavarde;
    if (a.vardas != b.vardas) return a.vardas < b.vardas;
    return a.galutinisVid < b.galutinisVid;
}

template <typename F>
inline void rusiuotiSu(std::vector<studentas> &v, F f) { std::sort(v.begin(), v.end(), f); }
template <typename F>
inline void rusiuotiSu(std::list<studentas> &l, F f) { l.sort(f); }

template <typename C>
inline void rusiuotiPagalPasirinkima(C &c) {
    switch (dabartinisRusiavimas()) {
        case Rusiavimas::Vardas:  rusiuotiSu(c, maziauPagalVarda);  break;
        case Rusiavimas::Pavarde: rusiuotiSu(c, maziauPagalPavarde); break;
        default:                  rusiuotiSu(c, maziauPagalBala);   break;
    }
}

inline void pasirinktiRusiavima() {
    using namespace std;
    cout << "\nPagal ka rusiuoti vargsiuku ir kietiaku failus?\n"
         << "1 - Pagal varda\n"
         << "2 - Pagal pavarde\n"
         << "3 - Pagal galutini bala\n"
         << "0 - Palikti dabartini (" << rusiavimoPavadinimas(dabartinisRusiavimas()) << ")\n"
         << "Pasirinkimas: ";
    int p;
    if (!(cin >> p)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        p = 0;
    }
    if (p >= 1 && p <= 3) dabartinisRusiavimas() = static_cast<Rusiavimas>(p);
    cout << "Rusiavimas: " << rusiavimoPavadinimas(dabartinisRusiavimas()) << "\n";
}

#endif
