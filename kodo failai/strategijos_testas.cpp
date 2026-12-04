#include "strategijos_testas.h"
#include "strategijos.h"
#include "konteineriai.h"
#include "timer.h"
#if __has_include("build_info.h")
#include "build_info.h"
#define ISPEJIMAS_JEI_NE_RELEASE() perspetiJeiNeOptimizuota()
#else
#define ISPEJIMAS_JEI_NE_RELEASE() ((void)0)
#endif
#include <algorithm>
#include <cctype>
#include <climits>
#include <filesystem>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <list>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

typedef vector<studentas> Vek;
typedef list<studentas> Sar;

const int BANDYMU = 3;
// 2 strategija su std::vector yra O(n^2): didesniems failams neleidziame (uztruktu valandas).
const int MAX_NAIVUS_VEKTORIUS = 100000;

// Strategiju vietos sarasuose (kad lenteliu kodas nesiremtu "pirmas/paskutinis").
enum VekIdx { V_S1 = 0, V_S2, V_S3A, V_S3B, V_S3C, V_S3D };
enum SarIdx { L_S1 = 0, L_S2, L_S3 };

template <typename C>
struct Strategija {
    string pavadinimas;
    function<void(C &, C &, C &)> vykdyti;
    int maxIrasu;
    bool aktyvi = true;   // ar si strategija pasirinkta matuoti
};

template <typename C>
struct Rezultatai {
    vector<int> dydziai;
    vector<vector<double>> vid, minL, maxL;   // [dydis][strategija]; -1 = nematuota
    vector<vector<size_t>> objektai;          // [dydis][strategija]
    vector<double> baitaiVienam;              // [dydis]
};

// Apytikslis vieno studento dydis atmintyje: sizeof + ND masyvas + ilgos eilutes.
template <typename C>
double vidBaitaiVienam(const C &c, size_t priedasMazgui) {
    if (c.empty()) return 0.0;
    static const size_t SSO = string().capacity();   // trumpos eilutes neuzima dinamines atminties
    double suma = 0.0;
    for (const auto &s : c) {
        suma += sizeof(studentas) + s.nd.capacity() * sizeof(int);
        if (s.vardas.capacity() > SSO)  suma += s.vardas.capacity() + 1;
        if (s.pavarde.capacity() > SSO) suma += s.pavarde.capacity() + 1;
    }
    return suma / c.size() + priedasMazgui;
}

// Patikrina, kad dalijimas teisingas: tikslus vargsiuku skaicius, visi jie < 5.0,
// o kietiakiai (atskirame konteineryje arba likusiame bendrame) visi >= 5.0.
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
        if (!st.aktyvi || n > st.maxIrasu) {
            vid.push_back(-1.0);
            mn.push_back(-1.0);
            mx.push_back(-1.0);
            objektai.push_back(0);
            continue;
        }
        double suma = 0.0, maz = 1e300, did = 0.0;
        size_t obj = 0;
        for (int b = 0; b < BANDYMU; b++) {
            C s = baze;                    // kopija NEiskaiciuojama i laika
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

// Min - max tarp bandymu: parodo, kiek stabilus matavimas (ypac svarbu std::list).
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
        auto sk = [](size_t o) { return o ? to_string(o) : string("-"); };
        auto mb = [b](size_t o) {
            if (!o) return string("-");
            ostringstream os;
            os << fixed << setprecision(2) << (o * b / 1048576.0);
            return os.str();
        };
        cout << "| " << left << setw(14) << rez.dydziai[i]
             << " | " << right << setw(16) << sk(o1)
             << " | " << right << setw(16) << sk(o3)
             << " | " << right << setw(12) << mb(o1)
             << " | " << right << setw(12) << mb(o3) << " |\n";
    }
    cout << linija;
}

// Perskaito viena eilute ir isima visus joje esancius sveikuosius skaicius.
// Tuscia eilute arba failo pabaiga -> tuscias sarasas (reiskia "numatytasis").
static vector<int> skaitytiSkaicius() {
    string eil;
    vector<int> sk;
    if (!getline(cin, eil)) return sk;   // EOF busena paliekame, kad main galetu baigti darba
    istringstream is(eil);
    int x;
    while (is >> x) sk.push_back(x);
    return sk;
}

static bool yra(const vector<int> &sk, int reiksme) {
    return find(sk.begin(), sk.end(), reiksme) != sk.end();
}

// Randa visus studentai<N>.txt failus dabartiniame aplanke ir grazina ju dydzius (N) didejimo tvarka.
static vector<int> rastiFailuDydzius() {
    vector<int> dydziai;
    for (const auto &e : filesystem::directory_iterator(".")) {
        if (!e.is_regular_file() || e.path().extension() != ".txt") continue;
        string pav = e.path().filename().string();
        if (pav.size() <= 13 || pav.rfind("studentai", 0) != 0) continue;
        string skaicius = pav.substr(9, pav.size() - 13);   // tarp "studentai" ir ".txt"
        if (skaicius.size() > 9 ||
            !all_of(skaicius.begin(), skaicius.end(), [](unsigned char c) { return isdigit(c) != 0; }))
            continue;
        dydziai.push_back(stoi(skaicius));
    }
    sort(dydziai.begin(), dydziai.end());
    dydziai.erase(unique(dydziai.begin(), dydziai.end()), dydziai.end());
    return dydziai;
}

void palygintiStrategijas() {
    ISPEJIMAS_JEI_NE_RELEASE();

    vector<int> radiniai = rastiFailuDydzius();
    if (radiniai.empty()) {
        cout << "Nerasta studentai*.txt failu - pirma pasirinkite meniu 5.\n";
        return;
    }

    cin.ignore(numeric_limits<streamsize>::max(), '\n');   // likutis po meniu numerio

    // --- 1) kurias strategijas matuoti ---
    cout << "\nKurias strategijas matuoti?\n"
         << "  1 - 1 strategija (du nauji konteineriai)\n"
         << "  2 - 2 strategija (vienas naujas konteineris + trynimas)\n"
         << "  3 - 3 strategija (algoritmai: vector partition ir kt., list splice)\n"
         << "  4 - visos (numatytasis, tiesiog Enter)\n"
         << "Pasirinkimas (galima keli, pvz. 1 3): ";
    vector<int> sk = skaitytiSkaicius();
    bool visos = sk.empty() || yra(sk, 0) || yra(sk, 4);
    bool s1 = visos || yra(sk, 1);
    bool s2 = visos || yra(sk, 2);
    bool s3 = visos || yra(sk, 3);
    if (!s1 && !s2 && !s3) {
        cout << "Pasirinkimas neatpazintas - matuojamos visos strategijos.\n";
        s1 = s2 = s3 = true;
    }

    // --- 2) kuriuos failus naudoti ---
    cout << "\nKuriuos failus naudoti?\n";
    for (size_t i = 0; i < radiniai.size(); i++)
        cout << "  " << (i + 1) << " - studentai" << radiniai[i] << ".txt\n";
    cout << "  0 - visus (numatytasis, tiesiog Enter)\n"
         << "Pasirinkimas (galima keli, pvz. 1 2 3): ";
    sk = skaitytiSkaicius();
    vector<int> naudojami;
    if (sk.empty() || yra(sk, 0)) {
        naudojami = radiniai;
    } else {
        for (int k : sk)
            if (k >= 1 && k <= (int)radiniai.size() &&
                find(naudojami.begin(), naudojami.end(), radiniai[k - 1]) == naudojami.end())
                naudojami.push_back(radiniai[k - 1]);
        sort(naudojami.begin(), naudojami.end());
    }
    if (naudojami.empty()) {
        cout << "Pasirinkimas neatpazintas - naudojami visi failai.\n";
        naudojami = radiniai;
    }

    // --- 3) kuriuos konteinerius matuoti ---
    cout << "\nKuriuos konteinerius matuoti?\n"
         << "  1 - std::vector\n"
         << "  2 - std::list\n"
         << "  3 - abu (numatytasis, tiesiog Enter)\n"
         << "Pasirinkimas: ";
    sk = skaitytiSkaicius();
    bool vek = sk.empty() || sk[0] != 2;
    bool sar = sk.empty() || sk[0] != 1;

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
    vekStr[V_S1].aktyvi = vek && s1;
    vekStr[V_S2].aktyvi = vek && s2;
    for (size_t i : {V_S3A, V_S3B, V_S3C, V_S3D}) vekStr[i].aktyvi = vek && s3;
    sarStr[L_S1].aktyvi = sar && s1;
    sarStr[L_S2].aktyvi = sar && s2;
    sarStr[L_S3].aktyvi = sar && s3;

    if (s2 && vek && any_of(naudojami.begin(), naudojami.end(), [](int n) { return n > MAX_NAIVUS_VEKTORIUS; }))
        cout << "\nPastaba: 2 strategija su std::vector praleidziama failams, didesniems uz "
             << MAX_NAIVUS_VEKTORIUS << " irasu (kvadratinis augimas, uztruktu valandas); lenteleje '-'.\n";

    Rezultatai<Vek> vekRez;
    Rezultatai<Sar> sarRez;

    for (int n : naudojami) {
        Vek baze;
        if (!skaitytiKonteineri("studentai" + to_string(n) + ".txt", baze)) {
            cout << "Nepavyko nuskaityti failo studentai" << n << ".txt\n";
            break;
        }
        Sar bazeList(baze.begin(), baze.end());
        cout << "Matuojamos strategijos: " << n << " irasu..." << endl;
        matuotiDydi(baze, n, vekStr, vekRez, vidBaitaiVienam(baze, 0));
        matuotiDydi(bazeList, n, sarStr, sarRez, vidBaitaiVienam(bazeList, 2 * sizeof(void *)));
    }

    if (vekRez.dydziai.empty()) return;

    cout << "\n  STUDENTU SKIRSTYMO STRATEGIJU APZVALGA (" << BANDYMU << " bandymu vidurkis)\n";
    cout << "  Strategijos:";
    if (s1) cout << " 1";
    if (s2) cout << " 2";
    if (s3) cout << " 3";
    cout << " | Failai:";
    for (int n : naudojami) cout << " " << n;
    cout << " | Konteineriai:" << (vek ? " vector" : "") << (sar ? " list" : "") << "\n";

    if (s1)
        spausdintiStrategijosLentele(
            1, "Bendro konteinerio skaidymas i du naujus konteinerius (vargsiukai ir kietiakiai).",
            vekRez, V_S1, sarRez, L_S1);
    if (s2)
        spausdintiStrategijosLentele(
            2, "Skaidymas panaudojant viena nauja konteineri (vargsiukai) ir trynima is bendro.",
            vekRez, V_S2, sarRez, L_S2);
    if (s3) {
        spausdintiStrategijosLentele(
            3, "Optimizuotas skaidymas (vector: partition + move, list: splice).",
            vekRez, V_S3B, sarRez, L_S3);
        if (vek) spausdintiVektoriaus3Variantus(vekRez);
    }

    vector<pair<string, size_t>> vekStulp, sarStulp;
    if (s1) { vekStulp.push_back({"1 strat.", V_S1}); sarStulp.push_back({"1 strat.", L_S1}); }
    if (s2) { vekStulp.push_back({"2 strat.", V_S2}); sarStulp.push_back({"2 strat.", L_S2}); }
    if (s3) { vekStulp.push_back({"3 strat. (partition)", V_S3B}); sarStulp.push_back({"3 strat. (splice)", L_S3}); }
    if (vek) spausdintiSklaida("std::vector", vekRez, vekStulp);
    if (sar) spausdintiSklaida("std::list", sarRez, sarStulp);

    if (vek) spausdintiAtminti("std::vector", vekRez, V_S1, s3 ? V_S3B : V_S2);
    if (sar) spausdintiAtminti("std::list", sarRez, L_S1, s3 ? L_S3 : L_S2);
}
