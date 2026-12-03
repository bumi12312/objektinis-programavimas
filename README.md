# Studentų galutinio balo skaičiavimas (v0.3)

## Testavimo sistema
- CPU: CPU Intel(R) Core(TM) Ultra 7 258V
- RAM: 32 GB
- Diskas: SSD (NVMe)
- Kompiliatorius: GNU GCC, Release režimas

## Matavimo metodika
Laikas matuojamas su `std::chrono`. Kiekvienas testas paleistas 3 kartus, lentelėse pateiktas vidurkis (sekundėmis).
Matuojami žingsniai: nuskaitymas iš failo, dalijimas į dvi grupes (`< 5.0` ir `>= 5.0`), rūšiavimas pagal galutinį balą, išvedimas į du failus.

## Failų kūrimo laikas

| Įrašų skaičius | Laikas (s) | 
|----------------|------------| 
| 1000 | 0.001455 |
| 10000 | 0.004054 | 
| 100000 | 0.035151 | 
| 1000000 | 0.32785 | 
| 10000000 | 3.32368 |

## std::vector

<img width="1474" height="346" alt="image" src="https://github.com/user-attachments/assets/f9591525-ed04-4f87-9f31-9c5f6424beca" />

## std::list

<img width="1462" height="352" alt="image" src="https://github.com/user-attachments/assets/53397496-2261-406d-9b55-91c3b442a718" />

## std::vector adresai

<img width="1160" height="278" alt="image" src="https://github.com/user-attachments/assets/f85c5739-0c60-41bc-8f00-bc2d82d3e78c" />

## std::list adresai

<img width="1160" height="272" alt="image" src="https://github.com/user-attachments/assets/6edf3e5b-e878-4513-be40-c20df53db692" />

## Išvados

- **Failų kūrimas** auga tiesiškai: 10 kartų daugiau įrašų užtrunka apie 10 kartų ilgiau (1 mln. – 0,33 s, 10 mln. – 3,32 s).
- **Bendra sparta.** `std::list` visą ciklą atlieka šiek tiek greičiau: su 1 mln. įrašų 2,45 s prieš 2,90 s (~16 %), su 10 mln. 30,62 s prieš 32,16 s (~5 %). Augant duomenų kiekiui pranašumas mažėja.
- **Rūšiavimas** sukuria šį skirtumą: su 1 mln. `list` 0,69 s prieš 1,25 s (1,8 karto greičiau), su 10 mln. 11,88 s prieš 15,57 s (1,3 karto). Tai didžiausia laiko dalis (`vector` 10 mln.: 48 %, `list`: 39 %). `list` rūšiuodamas tik perjungia rodykles, o `vector` perkelia 104 B dydžio objektus. Pranašumas mažėja, nes `list` rūšiavimas nuo 1 iki 10 mln. užtrunka 17 kartų ilgiau, o `vector` – 12,5 karto (talpyklos nepataikymai).
- **Nuskaitymas** abiem konteineriams beveik vienodas (10 mln.: 10,05 s ir 10,02 s), nes laiką lemia eilučių skaidymas. **Dalijimas** užima tik ~5–6 % laiko ir aiškaus nugalėtojo nėra.
- **Išvedimas į failus** su `list` lėtesnis (10 mln.: 6,85 s prieš 4,88 s, ~40 %), nes einama per išmėtytus mazgus. Su 1000 įrašų išvedimo laikas (0,016–0,021 s) neatitinka tendencijos ir yra matavimo paklaida.
- **Adresai atmintyje.** `vector` elementai guli iš eilės, 104 B žingsniu (`…f25a50`, `…f25ab8`, `…f25b20`; skirtumas `0x68` = `sizeof(studentas)`). `list` mazgai išmėtyti: pirmas yra apie 19 KB atstumu, antras ir trečias – 128 B, nes mazgas saugo ir dvi rodykles.
- **Bendra išvada.** Šioje užduotyje konteinerių skirtumas nedidelis (5–16 %): `list` laimi rūšiavimu, bet pralaimi išvedimu ir naudoja daugiau atminties (atmintis nematuota), o `vector` yra paprastesnis ir kompaktiškesnis.
