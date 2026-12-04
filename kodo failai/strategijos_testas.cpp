#include "strategijos_testas.h"
#include "strategijos.h"
#include "konteineriai.h"
#include "timer.h"
#include "build_info.h"
#include <algorithm>
#include <climits>
#include <functional>
#include <iomanip>
#include <iostream>
#include <list>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

typedef vector<studentas> Vek;
typedef list<studentas> Sar;

const int DYDZIAI[] = {1000, 10000, 100000, 1000000, 10000000};
const int BANDYMU = 3;
const int MAX_NAIVUS_VEKTORIUS = 100000;

enum VekIdx { V_S1 = 0, V_S2, V_S3A, V_S3B, V_S3C, V_S3D };
enum SarIdx { L_S1 = 0, L_S2, L_S3 };

template <typename C>
struct Strategija {
    string pavadinimas;
    function<void(C &, C &, C &)> vykdyti;
    int maxIrasu;
};

template <typename C>
struct Rezultatai {
    vector<int> dydziai;
    vector<vector<double>> vid, minL, maxL;
    vector<vector<size_t>> objektai;          
    vector<double> baitaiVienam;             
};

template <typename C>
double vidBaitaiVienam(const C &c, size_t priedasMazgui) {
    if (c.empty()) return 0.0;
    static const size_t SSO = string().capacity();   
    double suma = 0.0;
    for (const auto &s : c) {
        suma += sizeof(studentas) + s.nd.capacity() * sizeof(int);
        if (s.vardas.capacity() > SSO)  suma += s.vardas.capacity() + 1;
        if (s.pavarde.capacity() > SSO) suma += s.pavarde.capacity() + 1;
    }
    return suma / c.size() + priedasMazgui;
}

template <typename C>
bool arTeisingai(const C &s, const C &vargsiukai, const C &kietiakiai, size_t n, size_t tikVarg) {
    size_t tikKiet = n - tikVarg;
    if (vargsiukai.size() != tikVarg) return false;
    if (!all_of(vargsiukai.begin(), vargsiukai.end(), yraVargsiukas)) return false;
    bool atskirai = kietiakiai.size() == tikKiet &&
                    none_of(kietiakiai.begin(), kietiakiai.end(), yraVargsiukas);
    bool likoBendrame = kietiakiai.empty() && s.size() == tikKiet &&
                        none_of(s.begin(), s.end(), yraVargsiukas);
    return atskirai || likoBendrame;
}

template <typename C>
void matuotiDydi(const C &baze, int n, const vector<Strategija<C>> &strategijos,
                 Rezultatai<C> &rez, double baitaiVienam) {
    size_t tikVarg = count_if(baze.begin(), baze.end(), yraVargsiukas);
    vector<double> vid, mn, mx;
    vector<size_t> objektai;

    for (const auto &st : strategijos) {
        if (n > st.maxIrasu) {
            vid.push_back(-1.0);
            mn.push_back(-1.0);
            mx.push_back(-1.0);
            objektai.push_back(0);
            continue;
        }
        double suma = 0.0, maz = 1e300, did = 0.0;
        size_t obj = 0;
        for (int b = 0; b < BANDYMU; b++) {
            C s = baze; 
            C vargsiukai, kietiakiai;
            Timer t;
            st.vykdyti(s, vargsiukai, kietiakiai);
            double e = t.elapsed();
            suma += e;
            maz = std::min(maz, e);
            did = std::max(did, e);
            obj = s.size() + vargsiukai.size() + kietiakiai.size();
            if (!arTeisingai(s, vargsiukai, kietiakiai, (size_t)n, tikVarg))
                cout << "KLAIDA: strategija \"" << st.pavadinimas << "\" blogai padalino!\n";
        }
        vid.push_back(suma / BANDYMU);
        mn.push_back(maz);
        mx.push_back(did);
        objektai.push_back(obj);
    }
    rez.dydziai.push_back(n);
    rez.vid.push_back(vid);
    rez.minL.push_back(mn);
    rez.maxL.push_back(mx);
    rez.objektai.push_back(objektai);
    rez.baitaiVienam.push_back(baitaiVienam);
}

void spausdintiStrategijosLentele(int nr, const string &aprasymas,
                                  const Rezultatai<Vek> &vekRez, size_t vekIdx,
                                  const Rezultatai<Sar> &sarRez, size_t sarIdx) {
    cout << "\n" << nr << " strategija: " << aprasymas << "\n\n";
    cout << "+----------------+--------------+--------------+\n";
    cout << "| " << left << setw(14) << "Irasu skaicius"
         << " | " << right << setw(12) << "Vector (s)"
         << " | " << right << setw(12) << "List (s)" << " |\n";
    cout << "+----------------+--------------+--------------+\n";

    cout << fixed << setprecision(5);
    for (size_t i = 0; i < vekRez.dydziai.size(); i++) {
        double vLaikas = vekRez.vid[i][vekIdx];
        double lLaikas = sarRez.vid[i][sarIdx];

        cout << "| " << left << setw(14) << vekRez.dydziai[i] << " | ";
        if (vLaikas < 0) cout << right << setw(12) << "-";
        else             cout << right << setw(12) << vLaikas;

        cout << " | ";
        if (lLaikas < 0) cout << right << setw(12) << "-";
        else             cout << right << setw(12) << lLaikas;
        cout << " |\n";
    }
    cout << "+----------------+--------------+--------------+\n";
}

void spausdintiVektoriaus3Variantus(const Rezultatai<Vek> &r) {
    cout << "\nPapildoma: std::vector 3 strategijos algoritmu palyginimas (s):\n\n";
    const char *linija = "+----------------+----------------+----------------+----------------+----------------+\n";
    cout << linija;
    cout << "| " << left << setw(14) << "Irasu skaicius"
         << " | " << right << setw(14) << "3a copy+remove"
         << " | " << right << setw(14) << "3b partition"
         << " | " << right << setw(14) << "3c stable_part"
         << " | " << right << setw(14) << "3d remove_copy" << " |\n";
    cout << linija;
    cout << fixed << setprecision(5);
    for (size_t i = 0; i < r.dydziai.size(); i++) {
        cout << "| " << left << setw(14) << r.dydziai[i]
             << " | " << right << setw(14) << r.vid[i][V_S3A]
             << " | " << right << setw(14) << r.vid[i][V_S3B]
             << " | " << right << setw(14) << r.vid[i][V_S3C]
             << " | " << right << setw(14) << r.vid[i][V_S3D] << " |\n";
    }
    cout << linija;
}

template <typename C>
void spausdintiSklaida(const string &pavadinimas, const Rezultatai<C> &r,
                       const vector<pair<string, size_t>> &stulpeliai) {
    cout << "\n" << pavadinimas << " - laiku sklaida tarp " << BANDYMU << " bandymu (min - max, s):\n\n";
    const int W = 21;
    string linija = "+----------------+";
    for (size_t k = 0; k < stulpeliai.size(); k++) linija += string(W + 2, '-') + "+";
    cout << linija << "\n| " << left << setw(14) << "Irasu skaicius" << " |";
    for (const auto &s : stulpeliai) cout << " " << right << setw(W) << s.first << " |";
    cout << "\n" << linija << "\n";
    for (size_t i = 0; i < r.dydziai.size(); i++) {
        cout << "| " << left << setw(14) << r.dydziai[i] << " |";
        for (const auto &s : stulpeliai) {
            ostringstream os;
            if (r.vid[i][s.second] < 0) os << "-";
            else os << fixed << setprecision(4) << r.minL[i][s.second] << " - " << r.maxL[i][s.second];
            cout << " " << right << setw(W) << os.str() << " |";
        }
        cout << "\n";
    }
    cout << linija << "\n";
}

template <typename C>
void spausdintiAtminti(const string &pavadinimas, const Rezultatai<C> &rez, size_t idx1, size_t idx3) {
    cout << "\n" << pavadinimas << " - atmintis po dalijimo (apytiksl.):\n";
    const char *linija = "+----------------+------------------+------------------+--------------+--------------+\n";
    cout << linija;
    cout << "| " << left << setw(14) << "Irasu skaicius"
         << " | " << right << setw(16) << "1 strat. obj."
         << " | " << right << setw(16) << "2/3 strat. obj."
         << " | " << right << setw(12) << "1 strat. MB"
         << " | " << right << setw(12) << "2/3 str. MB" << " |\n";
    cout << linija;

    cout << fixed << setprecision(2);
    for (size_t i = 0; i < rez.objektai.size(); i++) {
        size_t o1 = rez.objektai[i][idx1];
        size_t o3 = rez.objektai[i][idx3];
        double b = rez.baitaiVienam[i];
        cout << "| " << left << setw(14) << rez.dydziai[i]
             << " | " << right << setw(16) << o1
             << " | " << right << setw(16) << o3
             << " | " << right << setw(12) << (o1 * b / 1048576.0)
             << " | " << right << setw(12) << (o3 * b / 1048576.0) << " |\n";
    }
    cout << linija;
}

void palygintiStrategijas() {
    perspetiJeiNeOptimizuota();

    vector<Strategija<Vek>> vekStr = {
        {"1 strat. (kopijavimas)", dalintiS1<Vek>, INT_MAX},
        {"2 strat. (erase)",       dalintiS2<Vek>, MAX_NAIVUS_VEKTORIUS},
        {"3a copy_if+remove_if",   dalintiVekS3a,  INT_MAX},
        {"3b partition",           dalintiVekS3b,  INT_MAX},
        {"3c stable_partition",    dalintiVekS3c,  INT_MAX},
        {"3d remove_copy_if",      dalintiVekS3d,  INT_MAX}
    };
    vector<Strategija<Sar>> sarStr = {
        {"1 strat. (kopijavimas)", dalintiS1<Sar>, INT_MAX},
        {"2 strat. (erase)",       dalintiS2<Sar>, INT_MAX},
        {"3 strat. (splice)",      dalintiListS3,  INT_MAX}
    };

    Rezultatai<Vek> vekRez;
    Rezultatai<Sar> sarRez;

    for (int n : DYDZIAI) {
        Vek baze;
        if (!skaitytiKonteineri("studentai" + to_string(n) + ".txt", baze)) {
            cout << "Failas studentai" << n << ".txt nerastas - pirma pasirinkite meniu 5.\n";
            break;
        }
        Sar bazeList(baze.begin(), baze.end());
        cout << "Matuojamos strategijos: " << n << " irasu..." << endl;
        matuotiDydi(baze, n, vekStr, vekRez, vidBaitaiVienam(baze, 0));
        matuotiDydi(bazeList, n, sarStr, sarRez, vidBaitaiVienam(bazeList, 2 * sizeof(void *)));
    }

    if (vekRez.dydziai.empty()) return;

    cout << "\n  STUDENTU SKIRSTYMO STRATEGIJU APZVALGA (" << BANDYMU << " bandymu vidurkis)\n";

    spausdintiStrategijosLentele(
        1, "Bendro konteinerio skaidymas i du naujus konteinerius (vargsiukai ir kietiakiai).",
        vekRez, V_S1, sarRez, L_S1);

    spausdintiStrategijosLentele(
        2, "Skaidymas panaudojant viena nauja konteineri (vargsiukai) ir trynima is bendro.",
        vekRez, V_S2, sarRez, L_S2);

    spausdintiStrategijosLentele(
        3, "Optimizuotas skaidymas (vector: partition + move, list: splice).",
        vekRez, V_S3B, sarRez, L_S3);

    spausdintiVektoriaus3Variantus(vekRez);

    spausdintiSklaida("std::vector", vekRez,
        {{"1 strat.", V_S1}, {"2 strat.", V_S2}, {"3 strat. (partition)", V_S3B}});
    spausdintiSklaida("std::list", sarRez,
        {{"1 strat.", L_S1}, {"2 strat.", L_S2}, {"3 strat. (splice)", L_S3}});

    spausdintiAtminti("std::vector", vekRez, V_S1, V_S3B);
    spausdintiAtminti("std::list", sarRez, L_S1, L_S3);
    cout << "\nMB - apytikslis vertinimas: objektu skaicius x vidutinis objekto dydis\n"
            "(sizeof(studentas) + ND masyvas + ilgos eilutes; std::list dar +2 rodykles),\n"
            "be atminties valdytojo antrasciu. Objektu skaicius yra tikslus.\n";
}
