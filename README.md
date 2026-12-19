# Kinema: rezervimi i biletave

Program në terminal, në C++, për rezervimin e biletave të kinemasë. Klienti zgjedh filmin dhe orarin, sheh sallën me ulëset e lira dhe të zëna, rezervon një ulëse dhe merr faturën. Administratori shton filma e shfaqje dhe sheh sa para ka hyrë.

Projekti 4 për lëndën Veglat bazë softuerike, FIEK, Universiteti i Prishtinës.

![Programi duke punuar: shtimi i filmit, harta e ulëseve, rezervimi i C7 dhe fatura](docs/demo.gif)

## Çka bën programi

- Shfaq filmat dhe shfaqjet me datë, orë dhe sallë.
- Vizaton sallën në terminal, ku `[ ]` është ulëse e lirë dhe `[X]` e zënë.
- Rezervon ulësen me kod si `C7` dhe nuk lejon dy rezervime në të njëjtën ulëse.
- Llogarit çmimin sipas biletës. Fëmijët, studentët dhe pensionistët kanë zbritje.
- Shtyp faturën pas rezervimit.
- Anulon biletën dhe e liron ulësen.
- Ruan të dhënat në `data/` si CSV dhe i ngarkon kur niset programi.

Versioni 1.0 është i plotë. Secila veçori u shtua me pull request të veçantë.

## Si ta nisësh

Të duhen Git dhe një kompajler C++17, si `g++`, `clang++` ose Visual Studio 2019+. CMake 3.10+ rekomandohet, por nuk është i domosdoshëm.

```bash
git clone https://github.com/alitinart/cinema-ticket-booking.git
cd cinema-ticket-booking
cmake -S . -B build
cmake --build build
./build/cinema
```

Në Windows programi është te `build\Debug\cinema.exe`. Nise nga dosja kryesore e projektit, që të gjejë `data/`.

Pa CMake, mjafton kompajleri:

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o cinema
./cinema
```

## Struktura

```
include/   headers, marrëveshja mes moduleve
src/       implementimet
data/      skedarët CSV
docs/      udhëzuesi i ekipit
```

## Si të kontribuosh

Askush nuk bën push direkt në `master`. Çdo ndryshim hyn me pull request dhe bashkohet pasi ta aprovojë një anëtar tjetër.

1. Krijo branch nga `master`. Përdor `feature/<emri>` për veçori, `fix/<emri>` për gabime dhe `docs/<emri>` për dokumentacion.
2. Bëj commits të vogla, me mesazh në anglisht në formatin `lloji(fusha): çfarë ndryshoi`, p.sh. `feat(movies): add search by title`. Llojet janë `feat`, `fix`, `docs`, `refactor`, `test` dhe `chore`.
3. Para PR-së bashko `master` më të ri në branch-in tënd dhe sigurohu që kompajlohet.
4. Hap PR-në dhe zgjidh rishikuesin.

```bash
git checkout master && git pull
git checkout -b feature/emri
# puno dhe bëj commit
git add .
git commit -m "feat(scope): short description"
git push -u origin feature/emri
# para PR-së
git checkout master && git pull
git checkout feature/emri && git merge master && git push
```

Rishikuesi komenton te **Files changed** dhe pyet për rastet e vështira: shkronja në vend të numrit, ulëse jashtë sallës, skedar CSV që mungon. Pastaj zgjedh **Request changes** ose **Approve**. Autori rregullon në të njëjtin branch dhe PR-ja përditësohet vetë.

Kur `git merge master` jep konflikt, gjej pjesët mes `<<<<<<<` dhe `>>>>>>>`, mbaj kodin e duhur nga të dyja anët, kompajlo dhe bëj commit me `merge: resolve conflict in <skedari>`.

Paratë i ruajmë në cent si `long long`, sepse `double` jep gabime rrumbullakimi. Funksionet në `include/` mos i ndrysho pa folur me ekipin.

## Ekipi

| Anëtari | Moduli |
|---|---|
| Nart Aliti | Repository, harta e ulëseve, rezervimet, ruajtja në skedarë |
| Omer Hoti | Filmat dhe shfaqjet |
| Hadi Kicaj | Biletat, çmimet, faturat, raportet |
| Pashtrik Gegaj | Menytë dhe leximi i hyrjes |

Profesori: Prof. Ass. Dr. Besmir Sejdiu
