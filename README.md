# Řešič vzorců pro Casio fx-9860GIII

Samostatná aplikace (add-in `.g1a`) pro kalkulačku **Casio fx-9860GIII**
(měla by běžet i na fx-9860GII / Graph 35+E II, testovaná na nich není). Obsahuje databázi 120 fyzikálních
vzorců. Vybereš vzorec, zadáš známé veličiny a program **dopočítá tu
neznámou, ať je ve vzorci kdekoli** – i když je pod odmocninou, v sinu,
ve jmenovateli nebo na obou stranách rovnice. U každé veličiny si šipkami
zvolíš jednotku (km/h, mA, °C, eV, nm, …) a převod se udělá sám.

## Instalace

1. Stáhni soubor [`Vzorce.g1a`](Vzorce.g1a).
2. Připoj kalkulačku USB kabelem k počítači; na kalkulačce zvol
   **F1 (USB Flash)**.
3. Zkopíruj `Vzorce.g1a` do kořene disku kalkulačky.
4. Kalkulačku bezpečně odpoj (vysunout disk). V hlavním menu přibude
   aplikace **Vzorce**.

## Ovládání

Hlavní menu: 1–5 kategorie vzorců, 6 převod jednotek, 7 konstanty,
8 nápověda. V seznamu vzorců se dole zobrazuje název vybraného vzorce.

Ve vzorci nech **jednu veličinu prázdnou (`?`)** – tu program spočítá.

| Klávesa | Funkce |
|---|---|
| ▲ ▼ | výběr veličiny |
| ◀ ▶ | změna jednotky vybrané veličiny |
| 0–9 . EXP (−) | zadání čísla, např. `1.6 EXP (−) 19` |
| + − × ÷ ^ x² ( ) | jednoduchý výpočet přímo ve vstupu (`2*pi`, `(5+3)/2`) |
| SHIFT EXP / SHIFT x² | π / odmocnina |
| DEL | smaže znak |
| AC/ON, F1 | smaže veličinu (stane se hledanou) |
| F2 | všechny hodnoty na začátek |
| EXE, F6 | výpočet (EXE při psaní jen potvrdí hodnotu) |
| EXIT | zpět |

Na obrazovce výsledku přepínáš ◀ ▶ jednotku výsledku. Má-li rovnice víc
řešení (např. čas v `s=v0*t+a*t^2/2` nebo dva elevační úhly u šikmého vrhu),
zobrazí se všechna a ▲ ▼ vybereš, které se má použít. Pokud existuje jen
záporné řešení veličiny, která bývá kladná (třeba čas), program na to
upozorní – obvykle je to chyba ve znaménku zadání.

Hodnoty zadané ve vzorci zůstanou zachované, dokud neotevřeš jiný vzorec.
Konstanty jako κ, c, h, k, ε₀, R a N_A jsou ve vzorcích zabudované;
tíhové zrychlení `g` je předvyplněné (9.81) a dá se přepsat.

**Zápis na displeji:** font kalkulačky nemá diakritiku ani řecká písmena,
proto: `C` = °C, `u` = mikro (µ), `Ohm` = Ω, `m2`/`m3` = m²/m³,
`al` = α, `om` = ω, `lam` = λ, `rho` = ρ, `eta` = η, `phi` = φ,
`kap` = κ, `dt` = Δt.

## Vzorce

**Kinematika** (18)

- `v=s/t` – Rovnomerny pohyb
- `v=v0+a*t` – Rychlost (rovn.zrychl)
- `s=v0*t+a*t^2/2` – Draha (rovn.zrychl)
- `v^2=v0^2+2*a*s` – Pohyb bez casu
- `s=(v0+v)*t/2` – Draha z rychlosti
- `h=g*t^2/2` – Volny pad - draha
- `v=g*t` – Volny pad - rychlost
- `v=sqrt(2*g*h)` – Rychlost dopadu
- `h=v0^2/(2*g)` – Svisly vrh - max.vyska
- `d=v0*sqrt(2*h/g)` – Vodorovny vrh - dolet
- `d=v0^2*sin(2al)/g` – Sikmy vrh - dolet
- `h=v0^2*sin(al)^2/(2g)` – Sikmy vrh - max.vyska
- `v=2*pi*r/T` – Obvodova rychlost
- `om=2*pi*f` – Uhlova rychlost
- `f=1/T` – Perioda a frekvence
- `v=om*r` – Obvodova a uhlova rychl.
- `a=v^2/r` – Dostredive zrychleni
- `a=om^2*r` – Dostred. zrychleni (om)

**Dynamika** (28)

- `F=m*a` – 2. Newtonuv zakon
- `FG=m*g` – Tihova sila
- `p=m*v` – Hybnost
- `F*t=m*(v-v0)` – Impuls sily
- `m1*v1+m2*v2=(m1+m2)*v` – Zachovani hybnosti
- `Ft=f*Fn` – Treci sila
- `a=g*(sin(al)-f*cos(al))` – Naklonena rovina
- `F=m*v^2/r` – Dostrediva sila
- `F=kap*m1*m2/r^2` – Gravitacni zakon
- `g=kap*M/r^2` – Gravitacni zrychleni
- `v=sqrt(kap*M/r)` – Kruhova rychlost
- `F=k*x` – Hookuv zakon
- `Ek=m*v^2/2` – Kineticka energie
- `Ep=m*g*h` – Potencialni energie
- `Ep=k*x^2/2` – Energie pruziny
- `W=F*s*cos(al)` – Mechanicka prace
- `P=W/t` – Vykon
- `P=F*v` – Vykon a rychlost
- `eta=P/P0` – Ucinnost
- `M=F*r` – Moment sily
- `p=F/S` – Tlak
- `p=rho*g*h` – Hydrostaticky tlak
- `Fvz=rho*V*g` – Vztlakova sila
- `rho=m/V` – Hustota
- `S1*v1=S2*v2` – Rovnice kontinuity
- `F1/S1=F2/S2` – Hydraulicky lis
- `T=2*pi*sqrt(l/g)` – Matematicke kyvadlo
- `T=2*pi*sqrt(m/k)` – Pruzinovy oscilator

**Elektřina a magnetismus** (32)

- `U=R*I` – Ohmuv zakon
- `I=Q/t` – Elektricky proud
- `P=U*I` – Elektricky vykon
- `P=R*I^2` – Vykon z proudu
- `P=U^2/R` – Vykon z napeti
- `W=U*I*t` – Elektricka prace
- `R=rho*l/S` – Odpor vodice
- `R=R0*(1+alf*dt)` – Odpor a teplota
- `R=R1+R2+R3` – Seriove zapojeni R
- `1/R=1/R1+1/R2` – Paralelni zapojeni R
- `F=k*Q1*Q2/r^2` – Coulombuv zakon
- `E=F/Q` – Intenzita el. pole
- `E=k*Q/r^2` – Pole bodoveho naboje
- `E=U/d` – Homogenni el. pole
- `C=Q/U` – Kapacita
- `C=eps0*epsr*S/d` – Deskovy kondenzator
- `W=C*U^2/2` – Energie kondenzatoru
- `1/C=1/C1+1/C2` – Kondenzatory serie
- `C=C1+C2` – Kondenzatory paralelne
- `U=Ue-Ri*I` – Svorkove napeti
- `I=Ue/(R+Ri)` – Ohm. zakon pro obvod
- `F=B*I*l*sin(al)` – Sila na vodic v mag.poli
- `F=B*Q*v*sin(al)` – Lorentzova sila
- `Ui=B*l*v` – Indukce v pohyb. vodici
- `Ui=N*dF/dt` – Faradayuv zakon indukce
- `U2/U1=N2/N1` – Transformator
- `W=L*I^2/2` – Energie civky
- `f=1/(2*pi*sqrt(L*C))` – Thomsonuv vzorec (LC)
- `XL=2*pi*f*L` – Induktance
- `XC=1/(2*pi*f*C)` – Kapacitance
- `U=Um/sqrt(2)` – Efektivni hodnota
- `m=A*I*t` – Faradayuv z. elektrolyzy

**Termika** (21)

- `Q=m*c*dt` – Teplo
- `Q=m*L` – Skupenske teplo
- `m1*c1*(t1-t)=m2*c2*(t-t2)` – Kalorimetricka rovnice
- `dl=alf*l0*dt` – Delkova roztaznost
- `dV=bet*V0*dt` – Objemova roztaznost
- `p*V=n*R*T` – Stavova rovnice
- `p*V=m/M*R*T` – Stavova rovnice (m, M)
- `p1*V1/T1=p2*V2/T2` – Stavova rce (stale m)
- `p1*V1=p2*V2` – Izotermicky dej
- `V1/T1=V2/T2` – Izobaricky dej
- `p1/T1=p2/T2` – Izochoricky dej
- `W=p*dV` – Prace plynu (izobar.)
- `Q=dU+W` – 1. termodynamicky zakon
- `eta=1-T2/T1` – Ucinnost Carnotova cyklu
- `eta=W/Q1` – Ucinnost tep. stroje
- `n=m/M` – Latkove mnozstvi
- `N=n*NA` – Pocet castic
- `vk=sqrt(3*R*T/M)` – Stredni kvadrat. rychl.
- `U=3/2*n*R*T` – Vnitrni en. (1atom.plyn)
- `Q=lam*S*dt*t/d` – Vedeni tepla
- `P=Q/t` – Tepelny vykon

**Optika** (21)

- `n=c/v` – Index lomu
- `n1*sin(a1)=n2*sin(a2)` – Zakon lomu (Snelluv)
- `sin(am)=n2/n1` – Mezni uhel
- `tan(aB)=n2/n1` – Brewsteruv uhel
- `1/a+1/a'=1/f` – Zobrazovaci rovnice
- `phi=1/f` – Opticka mohutnost
- `Z=-a'/a` – Pricne zvetseni
- `Z=y'/y` – Zvetseni z velikosti
- `f=r/2` – Kulove zrcadlo
- `phi=(n-1)*(1/r1+1/r2)` – Tenka cocka (vzduch)
- `Z=d/f` – Lupa
- `Z=f1/f2` – Dalekohled
- `Z=D*d/(f1*f2)` – Mikroskop
- `v=lam*f` – Vlneni (vlnova delka)
- `E=h*f` – Energie fotonu
- `E=h*c/lam` – Energie fotonu (lam)
- `h*f=Wv+Ek` – Fotoelektricky jev
- `b*sin(al)=k*lam` – Opticka mrizka
- `y=k*lam*l/d` – Dvojstrbina (Young)
- `lam=h/(m*v)` – de Broglieho vln. delka
- `p=h/lam` – Hybnost fotonu

## Jak to funguje

Každý vzorec je uložený jako rovnice `L = R`. Řešič (`src/solver.c`)
projde celý možný rozsah hledané veličiny (10⁻⁴⁰ až 10⁴⁰, u úhlů 0–90°
nebo 0–180°), najde všechna místa, kde rovnice mění znaménko, a zpřesní je
Brentovou metodou na plnou přesnost. Dvojice blízkých kořenů a dotykové
kořeny dohledá metodou zlatého řezu. Každé řešení se nakonec ověří
dosazením, takže se vyřadí např. póly u `1/a+1/a'=1/f`.

## Sestavení ze zdrojových kódů

Potřebuješ [fxSDK](https://git.planet-casio.com/Lephenixnoir/fxsdk)
a knihovnu [gint](https://git.planet-casio.com/Lephenixnoir/gint)
(nejsnáz přes GiteaPC: `giteapc install Lephenixnoir/fxsdk Lephenixnoir/sh-elf-binutils Lephenixnoir/sh-elf-gcc Lephenixnoir/OpenLibm Vhex-Kernel-Core/fxlibc Lephenixnoir/gint`).
Pak v kořeni projektu:

```bash
fxsdk build-fx
```

Výsledek je `Vzorce.g1a`.

### Testy a simulátor na PC

Bez fxSDK, stačí `gcc`:

```bash
make -C sim test
```

Test vygeneruje pro každý vzorec náhodná konzistentní data, postupně
každou veličinu „zapomene“ a ověří, že ji řešič dopočítá správně; navíc
kontroluje konkrétní příklady (dvě řešení, žádné řešení, dotykový kořen,
zdánlivý obraz čočky, …).

`sim/sim` je jednoduchý simulátor displeje: klávesy se zadají jako
argumenty a `@jmeno` uloží obrazovku do `jmeno.pbm`, např.:

```bash
make -C sim sim && cd sim && ./sim 1 DOWN DOWN EXE 1 0 EXE 1 0 EXE DOWN NEG 2 EXE UP EXE @vysledek
```

## Struktura

- `src/formulas.c` – databáze vzorců (snadno se přidávají další)
- `src/units.c` – jednotky a převody
- `src/solver.c` – numerický řešič
- `src/numfmt.c` – formátování čísel a vyhodnocení vstupu
- `src/main.c` – uživatelské rozhraní (gint)
- `sim/`, `test/` – simulátor a testy pro PC

## O vzniku projektu

Projekt vytvořila AI v nástroji [Claude Code](https://claude.com/claude-code)
od společnosti Anthropic, a to celý v jedné session (prosinec 2026).

- **Doba práce:** zhruba 25 minut od zadání po první funkční verzi. Do toho
  se počítá i stažení a kompilace celého toolchainu pro Casio (GCC pro
  procesor SuperH, fxSDK, gint), návrh databáze vzorců, numerického řešiče
  a uživatelského rozhraní, testy a simulátor displeje.
- **Spotřeba tokenů (odhad):** zhruba 80 požadavků na model; dohromady
  asi 6–7 milionů vstupních tokenů (z velké části znovu načítaná,
  cachovaná historie konverzace), kolem 150 tisíc nově zapsaných do cache
  a asi 80 tisíc výstupních tokenů (kód, texty, úvahy).
- **Cena (odhad podle ceníku API):** přibližně 3–8 USD, nejpravděpodobněji
  kolem 4 USD. Jde o odhad z délky konverzace, ne o změřenou hodnotu.
  Při práci v rámci předplatného Claude se nic navíc neplatí.
