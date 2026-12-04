# 1-oji užduotis (C++)

Programa skirta studentų galutiniams balams apskaičiuoti pagal namų darbų (vidurkį arba medianą) ir egzamino rezultatus, duomenims surūšiuoti, suskirstyti į dvi kategorijas (`< 5.0` ir `>= 5.0`) bei `std::vector` ir `std::list` konteinerių ir skirstymo strategijų spartai tirti.

---

<details>
<summary><b>Diegimo ir paleidimo instrukcija</b></summary>

1. **Atsisiųskite projektą:** atsisiųskite `.zip` archyvą iš GitHub ir išarchyvuokite jį į pasirinktą aplanką.
2. **Įsitikinkite, kad įdiegtas CMake:** terminale patikrinkite versiją komanda `cmake --version`. Jei neįdiegtas, atsisiųskite iš [cmake.org/download](https://cmake.org/download/) (Windows) arba įdiekite per terminalą (`brew install cmake` macOS, `sudo apt-get install cmake` Linux).
3. **Sukurkite `build` aplanką ir atidarykite jį terminale:** aplanke **"Kodo failai"** įvykdykite:
   ```bash
   mkdir build && cd build
   ```
4. **Sukonfigūruokite projektą:** terminale įveskite:
   ```bash
   cmake ..
   ```
   *(Jei Windows sistemoje naudojate MinGW, įveskite: `cmake -G "MinGW Makefiles" ..`)*
5. **Sukompiliuokite programą:** terminale įveskite:
   ```bash
   cmake --build . --config Release
   ```
   *(Arba `make` / `mingw32-make`, priklausomai nuo naudojamo kompiliatoriaus.)*
6. **Paleiskite programą:** `build` (arba `build\Release`) aplanke atsiras vykdomasis failas `studentai.exe` (Linux/macOS – `studentai`). Paleiskite jį paspaudę dukart arba terminale:
   ```bash
   .\studentai.exe          # Windows (MinGW)
   .\Release\studentai.exe  # Windows (MSVC)
   ./studentai              # Linux / macOS
   ```

</details>

<details>
<summary><b>Pagrindinės programos funkcijos</b></summary>

- **Duomenų įvestis ir generavimas:** rankinis duomenų įvedimas, atsitiktinis studentų generavimas, duomenų nuskaitymas iš failo bei 5 testinių failų (`1 000` – `10 000 000` įrašų) generavimas.
- **Galutinio balo skaičiavimas:** naudojama formulė {Galutinis} = 0.4*{ND} + 0.6*{Egzaminas} (pasirenkant ND vidurkį arba medianą).
- **Kategorizavimas ir rūšiavimas:** studentų skirstymas į dvi grupes (`< 5.0` ir `>= 5.0`), rūšiavimas pagal vardą, pavardę arba galutinį balą bei išvedimas į ekraną ar atskirus failus.
- **Konteinerių ir atminties tyrimas:** `std::vector` ir `std::list` operacijų laiko palyginimas (3 bandymų vidurkis), objektų adresų atmintyje stebėjimas bei 3 skirstymo strategijų efektyvumo analizė.

</details>

<details>
<summary><b>Versijų istorija (Releases)</b></summary>

- **v0.1** – Pradinė programos versija: rankinis duomenų įvedimas, atsitiktinis pažymių generavimas, galutinio balo skaičiavimas pagal vidurkį ir medianą, rezultatų išvedimas terminale.
- **v0.2** – Sukurtas studentų failų generatorius. Be to pridėta funkcija kuri suskaido studentus į dvi grupes, pirma - kurių galutinis pažymys >=5, antra - kurių galutinis pažymys <5. Taip pat pridėtas rikiavimas. Programos kodas išskaidytas į modulinius `.h` ir `.cpp` failus.
- **v0.3** – Patobulinta programos v0.2 versija ir atlikta studentų rūšiavimo bei duomenų suvedimo spartos analizė.

</details>

---

# Spartos analizė

Testavimo sistema:
- CPU: CPU Intel(R) Core(TM) Ultra 7 258V
- RAM: 32 GB
- Diskas: SSD (NVMe)
- Kompiliatorius: GNU GCC, Release režimas

<details>
<summary><b>Failų generavimas</b></summary>

| Įrašų skaičius | Laikas (s) | 
|----------------|------------| 
| 1000 | 0.001455 |
| 10000 | 0.004054 | 
| 100000 | 0.035151 | 
| 1000000 | 0.32785 | 
| 10000000 | 3.32368 |

</details>

<details>
<summary><b>Failų testavimas (vector tipo konteineriai)</b></summary>

1000 įrašų:

<img width="1784" height="270" alt="image" src="https://github.com/user-attachments/assets/721d3335-7a07-42cf-b258-4664d97821eb" />

10000 įrašų:

<img width="1802" height="272" alt="image" src="https://github.com/user-attachments/assets/926973bc-5434-468e-a124-a6b43d2ca107" />

100000 įrašų:

<img width="1816" height="274" alt="image" src="https://github.com/user-attachments/assets/42a95cb4-a098-4ed3-9685-565b414f235f" />

1000000 įrašų:

<img width="1844" height="262" alt="image" src="https://github.com/user-attachments/assets/5ad01bf7-f825-4364-a169-cfc5d8b93f75" />

10000000 įrašų:

<img width="1858" height="266" alt="image" src="https://github.com/user-attachments/assets/4c7dfe92-96e0-4dbc-84d9-5924e10a8c59" />

</details>

<details>
<summary><b>Failų testavimas (list tipo konteineriai)</b></summary>

1000 įrašų:

<img width="1782" height="272" alt="image" src="https://github.com/user-attachments/assets/0464fdb3-1402-4a3d-9db6-9b813c48cd0f" />

10000 įrašų:

<img width="1800" height="268" alt="image" src="https://github.com/user-attachments/assets/e0e3b1b7-af29-490d-9fec-a5366ce7f90e" />

100000 įrašų:

<img width="1812" height="270" alt="image" src="https://github.com/user-attachments/assets/b2bb8524-30f7-4af0-8541-5e1fa122ee4d" />

1000000 įrašų:

<img width="1842" height="268" alt="image" src="https://github.com/user-attachments/assets/f4093aad-2983-425d-a028-d82830a60009" />

10000000 įrašų:

<img width="1854" height="262" alt="image" src="https://github.com/user-attachments/assets/b9c89ac1-6baf-4429-bebb-1bbea4753857" />

</details>

<details>
<summary><b>Konteinerių palyginimas (<code>std::vector</code> vs <code>std::list</code>)</b></summary>

Matavimai atlikti apdorojant failus nuo `1 000` iki `10 000 000` įrašų (rūšiavimas pagal galutinį balą):

### 1 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 0.00187 | 0.00184 |
| Dalinimas | 0.00015 | 0.00016 |
| Rūšiavimas | 0.00022 | 0.00012 |
| Išvedimas (kietiakiai) | 0.00879 | 0.00787 |
| Išvedimas (vargšiukai) | 0.00628 | 0.00565 |
| **Viso** | **0.01731** | **0.01563** |

### 10 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 0.01206 | 0.01292 |
| Dalinimas | 0.00081 | 0.00155 |
| Rūšiavimas | 0.00190 | 0.00248 |
| Išvedimas (kietiakiai) | 0.01021 | 0.01915 |
| Išvedimas (vargšiukai) | 0.00624 | 0.00773 |
| **Viso** | **0.03123** | **0.04383** |

### 100 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 0.12939 | 0.13372 |
| Dalinimas | 0.01206 | 0.01823 |
| Rūšiavimas | 0.03116 | 0.09533 |
| Išvedimas (kietiakiai) | 0.08989 | 0.10513 |
| Išvedimas (vargšiukai) | 0.06908 | 0.07236 |
| **Viso** | **0.33157** | **0.42476** |

### 1 000 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 1.11905 | 1.42057 |
| Dalinimas | 0.11981 | 0.17740 |
| Rūšiavimas | 0.34569 | 1.71010 |
| Išvedimas (kietiakiai) | 0.63137 | 1.17117 |
| Išvedimas (vargšiukai) | 0.45631 | 0.78135 |
| **Viso** | **2.67222** | **5.26059** |

### 10 000 000 įrašų
| Operacija | Vector (s) | List (s) |
| :--- | :---: | :---: |
| Nuskaitymas | 2.94296 | 3.67503 |
| Dalinimas | 0.28958 | 0.46019 |
| Rūšiavimas | 1.14340 | 3.68235 |
| Išvedimas (kietiakiai) | 2.02912 | 2.70843 |
| Išvedimas (vargšiukai) | 1.44773 | 2.04600 |
| **Viso** | **7.85280** | **12.57200** |

</details>

<details>
<summary><b>Strategijų testavimas – Studentų skirstymo strategijų palyginimas (3 bandymų vidurkis)</b></summary>

- **1 strategija:** bendro konteinerio skaidymas į du naujus konteinerius (`vargsiukai` ir `kietiakiai`), paliekant pradinį konteinerį nepakeistą.
- **2 strategija:** vieno naujo konteinerio (`vargsiukai`) sukūrimas ir atitinkamų įrašų trynimas iš bendro konteinerio (`erase`). *(Pastaba: `std::vector` su `1 000 000` ir `10 000 000` įrašų šioje strategijoje netestuotas dėl kvadratinio $O(n^2)$ sudėtingumo – jau ties `100 000` įrašų vykdymas užtruko `18,66 s`).*
- **3 strategija:** optimizuotas skaidymas vietoje (`std::vector` – `std::partition` + elementų perkėlimas `std::make_move_iterator`, `std::list` – mazgų perkėlimas per `std::list::splice`).

### 1 strategija (s)
| Įrašų skaičius | Vector (s) | List (s) |
| :--- | :---: | :---: |
| 1 000 | 0.00021 | 0.00017 |
| 10 000 | 0.00161 | 0.00151 |
| 100 000 | 0.01320 | 0.01746 |
| 1 000 000 | 0.13609 | 0.21424 |
| 10 000 000 | 0.46285 | 0.47886 |

### 2 strategija (s)
| Įrašų skaičius | Vector (s) | List (s) |
| :--- | :---: | :---: |
| 1 000 | 0.00179 | 0.00014 |
| 10 000 | 0.16201 | 0.00064 |
| 100 000 | 18.65723 | 0.00747 |
| 1 000 000 | - | 0.07991 |
| 10 000 000 | - | 0.14764 |

### 3 strategija (s)
| Įrašų skaičius | Vector (s) | List (s) |
| :--- | :---: | :---: |
| 1 000 | 0.00004 | 0.00001 |
| 10 000 | 0.00033 | 0.00014 |
| 100 000 | 0.00324 | 0.00275 |
| 1 000 000 | 0.03116 | 0.02856 |
| 10 000 000 | 0.08643 | 0.06834 |

</details>

<details>
<summary><b>STL algoritmų palyginimas (<code>std::vector</code>, 3 strategija)</b></summary>

Palyginti keturi realizacijos variantai:
- **3a (`copy + remove`):** `std::copy_if` į `vargsiukai` + `std::remove_if` su `erase` pradiniame vektoriuje.
- **3b (`partition`):** `std::partition` + perkėlimas į `vargsiukai` ir `erase`.
- **3c (`stable_partition`):** `std::stable_partition` (išlaikant pradinę tvarką) + perkėlimas ir `erase`.
- **3d (`remove_copy_if`):** `std::remove_copy_if` + `std::remove_if` su `erase`.

| Įrašų skaičius | 3a copy+remove (s) | 3b partition (s) | 3c stable_part (s) | 3d remove_copy (s) |
| :--- | :---: | :---: | :---: | :---: |
| 1 000 | 0.00010 | 0.00004 | 0.00008 | 0.00018 |
| 10 000 | 0.00145 | 0.00033 | 0.00090 | 0.00158 |
| 100 000 | 0.01020 | 0.00324 | 0.00777 | 0.01431 |
| 1 000 000 | 0.10620 | 0.03116 | 0.06750 | 0.14352 |
| 10 000 000 | 0.30661 | 0.08643 | 0.26312 | 0.49473 |

</details>

<details>
<summary><b>Laikų sklaida (min – max per 3 bandymus) ir atminties sąnaudos</b></summary>

### `std::vector` laikų sklaida (s)
| Įrašų skaičius | 1 strategija | 2 strategija | 3 strategija (`partition`) |
| :--- | :---: | :---: | :---: |
| 1 000 | 0.0002 – 0.0002 | 0.0016 – 0.0021 | 0.0000 – 0.0001 |
| 10 000 | 0.0015 – 0.0017 | 0.1540 – 0.1769 | 0.0003 – 0.0003 |
| 100 000 | 0.0121 – 0.0151 | 18.3383 – 18.8210 | 0.0031 – 0.0034 |
| 1 000 000 | 0.1320 – 0.1389 | - | 0.0288 – 0.0327 |
| 10 000 000 | 0.3951 – 0.5548 | - | 0.0856 – 0.0870 |

### `std::list` laikų sklaida (s)
| Įrašų skaičius | 1 strategija | 2 strategija | 3 strategija (`splice`) |
| :--- | :---: | :---: | :---: |
| 1 000 | 0.0002 – 0.0002 | 0.0001 – 0.0003 | 0.0000 – 0.0000 |
| 10 000 | 0.0015 – 0.0016 | 0.0006 – 0.0007 | 0.0001 – 0.0002 |
| 100 000 | 0.0164 – 0.0191 | 0.0069 – 0.0083 | 0.0023 – 0.0032 |
| 1 000 000 | 0.1916 – 0.2501 | 0.0770 – 0.0826 | 0.0268 – 0.0310 |
| 10 000 000 | 0.4634 – 0.4966 | 0.1349 – 0.1643 | 0.0554 – 0.0941 |

### Apytikslės atminties sąnaudos po dalijimo
| Įrašų skaičius | 1 str. objektų sk. | 2/3 str. objektų sk. | Vector 1 str. (MB) | Vector 2/3 str. (MB) | List 1 str. (MB) | List 2/3 str. (MB) |
| :--- | :---: | :---: | :---: | :---: | :---: | :---: |
| 1 000 | 2 000 | 1 000 | 0.26 | 0.13 | 0.27 | 0.13 |
| 10 000 | 20 000 | 10 000 | 2.59 | 1.30 | 2.67 | 1.34 |
| 100 000 | 200 000 | 100 000 | 25.94 | 12.97 | 26.70 | 13.35 |
| 1 000 000 | 2 000 000 | 1 000 000 | 259.40 | 129.70 | 267.03 | 133.51 |
| 10 000 000 | 5 829 988 | 2 914 994 | 756.15 | 378.07 | 778.39 | 389.19 |

</details>

---

# Išvados

1. **`std::vector` ir `std::list` palyginimas:** Mažuose failuose (`1 000` įrašų) abiejų konteinerių sparta panaši (`0,017 s` vs `0,016 s`), nes laiką lemia disko I/O operacijos. Nuo `100 000` įrašų `std::vector` tampa ~2 kartus spartesnis (`2,67 s` vs `5,26 s` ties `1 000 000` įrašų), ypač rūšiavimo etape (`0,35 s` vs `1,71 s`), dėl nuoseklaus duomenų išdėstymo atmintyje.
2. **Skirstymo strategijos:** **1 strategija** veikia tiesiniu $O(n)$ laiku, bet sunaudoja dvigubai daugiau atminties (`259,4 MB` vs `129,7 MB` ties `1 000 000` įrašų). **2 strategija** efektyvi tik `std::list` ($O(1)$ trynimas), o `std::vector` dėl elementų perstūmimo ($O(n^2)$) ties `100 000` įrašų užtrunka net `18,66 s`. **3 strategija** yra optimaliausia: taupo pusę atminties ir veikia greičiausiai (`0,086 s` vektoriui ir `0,068 s` sąrašui ties `10 000 000` įrašų).
3. **STL algoritmai (`std::vector`):** Greičiausias yra **`std::partition`** (`0,086 s` ties `10 000 000` įrašų), nes pergrupuoja elementus vienu praėjimu vietoje. **`std::stable_partition`** veikia ~3 kartus lėčiau (`0,263 s`) dėl pradinės tvarkos išlaikymo, o dvigubo praėjimo algoritmai (`copy_if + remove_if`, `remove_copy_if`) yra lėčiausi (`0,307 s` – `0,495 s`).
