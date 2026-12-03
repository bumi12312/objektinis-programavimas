#ifndef LENTELE_H
#define LENTELE_H

#include <iostream>
#include <iomanip>
#include <string>

inline void lenteleAntraste() {
    std::cout << "\n| " << std::setw(10) << "Irasu"
              << " | " << std::setw(11) << "Nuskaitymas"
              << " | " << std::setw(9)  << "Dalinimas"
              << " | " << std::setw(10) << "Rusiavimas"
              << " | " << std::setw(9)  << "Isvedimas"
              << " | " << std::setw(8)  << "Viso" << " |\n";
    std::cout << "|-----------:|------------:|----------:|-----------:|----------:|---------:|\n";
}

inline void lenteleEilute(int n, double nusk, double dal, double rus, double isv) {
    std::cout << std::fixed << std::setprecision(4)
              << "| " << std::setw(10) << n
              << " | " << std::setw(11) << nusk
              << " | " << std::setw(9)  << dal
              << " | " << std::setw(10) << rus
              << " | " << std::setw(9)  << isv
              << " | " << std::setw(8)  << nusk + dal + rus + isv << " |\n";
}

inline void lenteleKlaida(int n) {
    std::cout << "| " << std::setw(10) << n
              << " | failas nerastas - pirma pasirinkite meniu 5"
              << " |\n";
}

#endif
