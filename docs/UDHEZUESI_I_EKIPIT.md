# Udhëzuesi i ekipit: kush çfarë bën dhe kur

**Projekti:** Kinema – Sistemi i Rezervimit të Biletave (C++)
**Repository:** `cinema-ticket-booking`
**Dorëzimi:** linku i repository-t në GitHub

## Ndarja e punës

| Anëtari | Roli | Skedarët |
|---|---|---|
| **Nart Aliti** | Pronari i repo-s, integruesi, pjesët më komplekse | `SeatMap.*`, rezervimet në `Cinema.cpp`, `FileManager.*`, release |
| **Omer Hoti** | Filmat, shfaqjet dhe kërkimi | `Movie.h`, pjesa "Filmat dhe shfaqjet" në `Cinema.cpp` |
| **Hadi Kicaj** | Biletat, çmimet, raportet, menyja e administratorit | `Ticket.*`, pjesa "Raportet" në `Cinema.cpp`, `adminMenu` në `Menu.cpp` |
| **Pashtrik Gegaj** | Menyja kryesore, menyja e klientit, hyrja nga përdoruesi | `Menu.*` pa `adminMenu`, `Utils.*` |

Të gjithë skedarët header në `include/` janë **kontrata**: secili implementon funksionet e veta në `src/` pa pritur të tjerët. Kërkoni `TODO(EmriJuaj)` në kod për të parë çfarë ju takon.

---

## Faza 0: Përgatitja (dita 1)

**Nart:**
1. Krijo repository-n `cinema-ticket-booking` në GitHub (pa README, pa .gitignore, sepse i kemi).
2. Push skeletin e projektit (commit-i i parë).
3. Settings → Collaborators: fto Omerin, Hadin dhe Pashtrikun.
4. Settings → Branches → Add rule për `master`: *Require a pull request before merging*, *Require approvals: 1*.
5. Krijo Issues për çdo detyrë më poshtë dhe caktoji personit përkatës. Krijo milestone `v1.0`.
6. Projects → krijo bordin: *To do → In progress → Review → Done*.

**Omer, Hadi, Pashtrik:**
```bash
git config --global user.name "Emri Mbiemri"
git config --global user.email "emaili-i-github-it"
git clone https://github.com/<nart>/cinema-ticket-booking.git
cd cinema-ticket-booking
cmake -S . -B build
cmake --build build
./build/cinema
```

---

## Faza 1: Zhvillimi (ditët 2–6)

Secili ka **një branch dhe një pull request**. Brenda branch-it bën disa commits të vogla, një për çdo pjesë. Kodi i gatshëm për Omerin, Hadin dhe Pashtrikun është në PDF-në e ekipit.

### 👤 Omer Hoti: filmat, shfaqjet dhe kërkimi
Branch: `feature/filmat` · 5 commits · rishikon: Pashtrik
1. `addMovie()`, `findMovie()`
2. `addShowtime()`, `findShowtime()`, `getShowtimesForMovie()`
3. `removeMovie()`: nuk lejohet fshirja nëse ka bileta të shitura
4. Deklarimi i `searchMovies()` në `Cinema.h`
5. `searchMovies()`: kërkim sipas titullit ose zhanrit

### 👤 Hadi Kicaj: biletat, raportet dhe menyja e administratorit
Branch: `feature/biletat-dhe-raportet` · 6 commits · rishikon: Omer
1. `ticketTypeName()`
2. `calculatePrice()` me zbritjet (fëmijë 50%, student 30%, pensionist 40%)
3. `printReceipt()`
4. `totalRevenueCents()`
5. `revenueForMovieCents()`
6. `Menu::adminMenu()`: shto film, fshi film, shto shfaqje, raporti

### 👤 Pashtrik Gegaj: menytë dhe hyrja
Branch: `feature/menyte` · 5 commits · rishikon: Hadi
1. `readInt()` dhe `readLine()`: nuk rrëzohen kur shkruhen shkronja
2. `formatMoney()`, `printSuccess()`, `printError()`
3. `Menu::run()`: menyja kryesore
4. `customerMenu()`: shiko dhe kërko filmat. **Pret PR-në e Omerit**, sepse përdor `searchMovies()`.
5. `customerMenu()`: rezervo dhe anulo

### 👤 Nart Aliti: harta e ulëseve, rezervimet dhe ruajtja
Branch: `feature/rezervimet` · rishikon: Omer
1. `SeatMap`: `isAvailable()`, `book()`, `release()`, `availableCount()`
2. `parseSeat()` dhe `seatLabel()`: "C7" ↔ (2, 6)
3. `display()`: vizatimi i sallës
4. `seatsFor()`, `bookSeat()`, `cancelTicket()`, `findTicket()` në `Cinema.cpp`
5. `FileManager::save()` dhe `load()` për skedarët CSV

Në fund Nart krijon release `v1.0` (shih Fazën 4).

---

## Faza 2: Rishikimi i kodit

| Autori i PR-së | Rishikuesi |
|---|---|
| Omer | Pashtrik |
| Hadi | Omer |
| Pashtrik | Hadi |
| Nart | Omer |

Komente të mira për këtë projekt:
- "Çka ndodh nëse dikush rezervon `Z99` ose `A0`?"
- "Dy klientë rezervojnë të njëjtën ulëse: a e ndalojmë?"
- "Pse `double` për çmimin? Le të përdorim cent (`long long`)."
- "Nëse `movies.csv` mungon, programi s'duhet të rrëzohet."
- "Ky funksion është shumë i gjatë, a mund ta ndajmë?"

**Të paktën një herë secili zgjedh *Request changes*** dhe autori e rregullon. Kjo duket shumë mirë te profesori.

Pas çdo merge, të gjithë:
```bash
git checkout master && git pull
git checkout <branch-i-juaj> && git merge master
```

---

## Faza 3: Konfliktet

Nart, Omer dhe Hadi punojnë në `Cinema.cpp`, Hadi dhe Pashtrik në `Menu.cpp`, prandaj do të ketë konflikte. Kjo është mirë: zgjidhja e tyre tregon që e kuptojmë merge-in. Hapat janë te seksioni "Si të kontribuosh" në [README.md](../README.md#si-të-kontribuosh).

---

## Faza 4: Përfundimi (2 ditët e fundit)

1. Secili bën `git clone` nga e para, kompajlon dhe teston rrjedhën e plotë:
   Administrator → shto film dhe shfaqje → Klient → rezervo C7 → shiko faturën → dil → nis përsëri → C7 është ende e zënë → anulo → C7 lirohet.
2. Nart përditëson README me një shembull të daljes në terminal (harta e ulëseve, fatura).
3. Nart krijon release-in:
   ```bash
   git checkout master && git pull
   git tag -a v1.0 -m "Versioni 1.0"
   git push origin v1.0
   ```
   Në GitHub → Releases → *Draft a new release* → zgjidh `v1.0`, shkruaj ndryshimet.
4. Dorëzohet linku i repository-t.

---

## ✅ Lista e kontrollit para dorëzimit

- [ ] I gjithë kodi, dokumentacioni dhe të dhënat shembull janë në repo
- [ ] 4 pull requests, një për secilin, me përshkrim dhe rishikim
- [ ] Të paktën një PR me *Request changes* që është rregulluar
- [ ] Të paktën një konflikt i zgjidhur dhe i përmendur në PR
- [ ] Secili anëtar ka shumë commits të vogla gjatë disa ditëve (*Insights → Contributors*)
- [ ] Asnjë push direkt në `master` pas commit-it të parë
- [ ] Issues të lidhura me PR (`Closes #3`)
- [ ] README: përshkrimi, si nisët lokalisht, si kontribuohet, ekipi
- [ ] Release `v1.0`
