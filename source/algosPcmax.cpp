#include <iostream>
#include <vector>
#include <algorithm>
#include <climits>
#include <cmath>
#include <random>
#include <numeric>
#include "algosPcmax.h"

namespace algosPcmax {

    // Algorytm zachłanny (LPT - Longest Processing Time)
    // Przydziela każde zadanie do maszyny o najmniejszym aktualnym obciążeniu
    Wynik zachlanny(int m, const std::vector<int>& p) {
        int n = p.size(); // liczba zadań

        Wynik wynik;
        wynik.czas_pracy.resize(m, 0);        // inicjalizacja czasów pracy maszyn na 0
        wynik.przydzial_zadan.resize(n, 0);    // inicjalizacja przydziału zadań

        // Dla każdego zadania znajdź maszynę o najmniejszym obciążeniu
        for (int i = 0; i < n; i++) {
            int minimalna_wartosc = INT_MAX;
            int minimalny_indeks = 0;

            // Szukanie maszyny z minimalnym czasem pracy
            for (int j = 0; j < m; j++) {
                if (wynik.czas_pracy[j] < minimalna_wartosc) {
                    minimalna_wartosc = wynik.czas_pracy[j];
                    minimalny_indeks = j;
                }
            }

            // Przydziel zadanie do maszyny o najmniejszym obciążeniu
            wynik.czas_pracy[minimalny_indeks] += p[i];
            wynik.przydzial_zadan[i] = minimalny_indeks;
        }

        // Oblicz Cmax (maksymalny czas pracy wśród maszyn)
        wynik.cmax = *std::max_element(wynik.czas_pracy.begin(), wynik.czas_pracy.end());

        return wynik;
    }

    // Oblicza wynik (Cmax + przydział) dla danej kolejności zadań - dziala tak samo jak zachlanny
    // Zadania są wrzucane w podanej kolejności na maszynę o najmniejszym obciążeniu (list scheduling)
    Wynik obliczWynik(int m, const std::vector<int>& p, const std::vector<int>& kolejnosc) {
        if (m <= 0 || p.empty()) return Wynik{};
        int n = kolejnosc.size();

        static std::vector<int> czas_pracy;
        czas_pracy.assign(m, 0);

        Wynik wynik;
        wynik.przydzial_zadan.resize(p.size(), 0);

        for (int i = 0; i < n; i++) {
            int zadanie = kolejnosc[i];
            int minimalna_wartosc = czas_pracy[0];
            int minimalny_indeks = 0;

            for (int j = 1; j < m; j++) {
                if (czas_pracy[j] < minimalna_wartosc) {
                    minimalna_wartosc = czas_pracy[j];
                    minimalny_indeks = j;
                }
            }
            czas_pracy[minimalny_indeks] += p[zadanie];
            wynik.przydzial_zadan[zadanie] = minimalny_indeks;
        }

        wynik.czas_pracy = czas_pracy;
        wynik.cmax = *std::max_element(czas_pracy.begin(), czas_pracy.end());
        return wynik;
    }

    // Szybkie obliczanie samego Cmax bez alokacji pamięci wewnątrz pętli wyżarzania
    static inline int obliczTylkoCmax(int m, const std::vector<int>& p, const std::vector<int>& kolejnosc) {
        static std::vector<int> czas_pracy;
        czas_pracy.assign(m, 0);
        int n = kolejnosc.size();

        for (int i = 0; i < n; i++) {
            int zadanie = kolejnosc[i];
            int minimalna_wartosc = czas_pracy[0];
            int minimalny_indeks = 0;

            for (int j = 1; j < m; j++) {
                if (czas_pracy[j] < minimalna_wartosc) {
                    minimalna_wartosc = czas_pracy[j];
                    minimalny_indeks = j;
                }
            }
            czas_pracy[minimalny_indeks] += p[zadanie];
        }

        return *std::max_element(czas_pracy.begin(), czas_pracy.end());
    }

    // Tworzy nową kolejność zadań (sąsiad) przez zamianę dwóch losowych pozycji w permutacji
    std::vector<int> stworzRozwiazanie(const std::vector<int>& bazoweRozwiazanie) {
        std::vector<int> nowe = bazoweRozwiazanie;
        int n = nowe.size();
        if (n < 2) return nowe;

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dis(0, n - 1);
        std::uniform_int_distribution<int> moveType(0, 1);

        int i = dis(gen);
        int j = dis(gen);
        while (j == i) {
            j = dis(gen);
        }

        if (moveType(gen) == 0) {
            // Ruch 1: Zamiana dwóch zadań (Swap)
            std::swap(nowe[i], nowe[j]);
        } else {
            // Ruch 2: Przesunięcie zadania w inne miejsce (Insert)
            int zadanie = nowe[i];
            nowe.erase(nowe.begin() + i);
            nowe.insert(nowe.begin() + j, zadanie);
        }
        return nowe;
    }

    // Algorytm symulowanego wyżarzania dla PCmax
    // Rozwiązanie = permutacja zadań (kolejność wrzucania na pierwszą wolną maszynę)
    Wynik symulacjaWyzarzania(int m, const std::vector<int>& p, double temp, double tempoChlodzenia, unsigned int iterations, double progChlodzenia) {
        int n = p.size();
        if (m <= 0 || n == 0) return Wynik{};

        std::vector<int> obecnaKolejnosc(n);
        std::iota(obecnaKolejnosc.begin(), obecnaKolejnosc.end(), 0);

        // Oblicz wynik dla startowej kolejności
        int obecnyCmax = obliczTylkoCmax(m, p, obecnaKolejnosc);

        // Zapamiętaj najlepsze znalezione rozwiązanie
        std::vector<int> najlepsza = obecnaKolejnosc;
        int najlepszyCmax = obecnyCmax;

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dis(0.0, 1.0);
        std::uniform_int_distribution<int> idxDis(0, n - 1);
        std::uniform_int_distribution<int> moveType(0, 1);

        double tempStartowa = temp;
        unsigned int bezPoprawy = 0;
        unsigned int limitBezPoprawy = std::max(100u, iterations / 8);

        for (unsigned int iter = 0; iter < iterations; iter++) {
            int i = (n > 1) ? idxDis(gen) : 0;
            int j = (n > 1) ? idxDis(gen) : 0;
            while (n > 1 && j == i) {
                j = idxDis(gen);
            }

            int move = moveType(gen);
            int przeniesioneZadanie = obecnaKolejnosc[i];

            // Stwórz sąsiada w miejscu (bez kopiowania wektora)
            if (move == 0) {
                std::swap(obecnaKolejnosc[i], obecnaKolejnosc[j]);
            } else {
                obecnaKolejnosc.erase(obecnaKolejnosc.begin() + i);
                obecnaKolejnosc.insert(obecnaKolejnosc.begin() + j, przeniesioneZadanie);
            }

            int nowyCmax = obliczTylkoCmax(m, p, obecnaKolejnosc);
            int roznica = nowyCmax - obecnyCmax;

            // Akceptuj lepsze rozwiązanie lub gorsze z zadanym prawdopodobieństwem(Boltzmana?)
            if (roznica < 0 || dis(gen) < std::exp(-(double)roznica / temp)) {
                obecnyCmax = nowyCmax;

                if (obecnyCmax < najlepszyCmax) {
                    najlepsza = obecnaKolejnosc;
                    najlepszyCmax = obecnyCmax;
                    bezPoprawy = 0;
                } else {
                    bezPoprawy++;
                }
            } else {
                // Cofnij ruch, jeśli odrzucony
                if (move == 0) {
                    std::swap(obecnaKolejnosc[i], obecnaKolejnosc[j]);
                } else {
                    obecnaKolejnosc.erase(obecnaKolejnosc.begin() + j);
                    obecnaKolejnosc.insert(obecnaKolejnosc.begin() + i, przeniesioneZadanie);
                }
                bezPoprawy++;
            }

            // Reheating: podgrzanie temperatury przy braku poprawy przez dłuższą liczbę iteracji
            if (bezPoprawy >= limitBezPoprawy) {
                temp = std::max(temp, tempStartowa * 0.25);
                bezPoprawy = 0;
            }

            // Chłodzenie 
            temp *= tempoChlodzenia;

            if (temp < progChlodzenia)
                break;
        }

        return obliczWynik(m, p, najlepsza);
    }

   // Ruchy w sąsiedztwie: przeniesienie zadania (Relocate) lub zamiana dwóch zadań między maszynami (Swap)
        // Ruchy w sąsiedztwie: przeniesienie zadania (Relocate) lub zamiana dwóch zadań między maszynami (Swap)
    Wynik symulacjaWyzarzaniaBezposrednia(int m, const std::vector<int>& p, double temp, double tempoChlodzenia, unsigned int iterations, double progChlodzenia) {
        int n = static_cast<int>(p.size());
        if (m <= 1 || n == 0) {
            return zachlanny(m, p);
        }

        // Parametry reheatingu
        const double tempPoczatkowa = temp;
        const unsigned int limitBezPoprawy = std::max(100u, iterations / 10); // próg stagnacji
        const double wspolczynnikPodgrzania = 0.5;                            // skala podgrzania (0.5 -> 0.25 -> 0.125)
        const unsigned int maxPodgrzan = 3;                                   // maksymalna liczba podgrzań

        unsigned int bezPoprawy = 0;
        unsigned int liczbaPodgrzan = 0;
        double obecnaSkalaPodgrzania = wspolczynnikPodgrzania;

        // Startujemy od gotowego harmonogramu z algorytmu zachłannego
        Wynik obecny = zachlanny(m, p);
        Wynik najlepszy = obecny;

        static std::random_device rd;
        static std::mt19937 gen(rd());
        std::uniform_real_distribution<double> disReal(0.0, 1.0);
        std::uniform_int_distribution<int> disZadanie(0, n - 1);
        std::uniform_int_distribution<int> disInnaMaszyna(0, m - 2);

        for (unsigned int iter = 0; iter < iterations; iter++) {
            // 50% szans na zamianę (Swap), 50% na przeniesienie (Relocate)
            bool czyZamiana = (n >= 2) && (disReal(gen) < 0.5);

            int u = disZadanie(gen);
            // W 70% przypadków wybieramy zadanie z maszyny o największym obciążeniu (krytycznej)
            if (disReal(gen) < 0.70) {
                int maxM = static_cast<int>(std::max_element(obecny.czas_pracy.begin(), obecny.czas_pracy.end()) - obecny.czas_pracy.begin());
                int startIdx = disZadanie(gen);
                for (int k = 0; k < n; k++) {
                    int kandydat = (startIdx + k) % n;
                    if (obecny.przydzial_zadan[kandydat] == maxM) {
                        u = kandydat;
                        break;
                    }
                }
            }

            int m1 = obecny.przydzial_zadan[u];
            int v = -1;
            int m2 = -1;

            if (czyZamiana) {
                v = disZadanie(gen);
                m2 = obecny.przydzial_zadan[v];
                // Jeśli wylosowano zadania z tej samej maszyny, robimy przeniesienie
                if (m1 == m2) {
                    czyZamiana = false;
                }
            }

            if (!czyZamiana) {
                // Losowanie maszyny innej niż m1 bez pętli while
                m2 = disInnaMaszyna(gen);
                if (m2 >= m1) m2++;
            }

            // Zapamiętujemy stare obciążenia tylko dwóch modyfikowanych maszyn
            int staryCzasM1 = obecny.czas_pracy[m1];
            int staryCzasM2 = obecny.czas_pracy[m2];

            // Aktualizacja wykresu Gantta
            if (czyZamiana) {
                obecny.czas_pracy[m1] += p[v] - p[u];
                obecny.czas_pracy[m2] += p[u] - p[v];
            } else {
                obecny.czas_pracy[m1] -= p[u];
                obecny.czas_pracy[m2] += p[u];
            }

            // Wyznaczenie nowego Cmax:
            // Jeśli żadna z dwóch maszyn nie była wcześniej maszyną krytyczną zostawia poprzedni
            int nowyCmax;
            if (staryCzasM1 < obecny.cmax && staryCzasM2 < obecny.cmax) {
                nowyCmax = std::max(obecny.cmax, std::max(obecny.czas_pracy[m1], obecny.czas_pracy[m2]));
            } else {
                nowyCmax = *std::max_element(obecny.czas_pracy.begin(), obecny.czas_pracy.end());
            }

            int roznica = nowyCmax - obecny.cmax;
            bool poprawaGlobalna = false;

            // Kryterium akceptacji (dla roznica <= 0 omijamy)
            if (roznica <= 0 || disReal(gen) < std::exp(-static_cast<double>(roznica) / temp)) {
                if (czyZamiana) {
                    obecny.przydzial_zadan[u] = m2;
                    obecny.przydzial_zadan[v] = m1;
                } else {
                    obecny.przydzial_zadan[u] = m2;
                }
                obecny.cmax = nowyCmax;

                if (obecny.cmax < najlepszy.cmax) {
                    najlepszy = obecny;
                    poprawaGlobalna = true;
                }
            } else {
                // Odrzucenie ruchu
                obecny.czas_pracy[m1] = staryCzasM1;
                obecny.czas_pracy[m2] = staryCzasM2;
            }

            // Licznik stagnacji
            if (poprawaGlobalna) {
                bezPoprawy = 0;
            } else {
                bezPoprawy++;
            }

            temp *= tempoChlodzenia;

            // Reheating: podgrzanie przy braku poprawy (tylko gdy temperatura faktycznie już spadła)
            if (bezPoprawy >= limitBezPoprawy && liczbaPodgrzan < maxPodgrzan) {
                double tempDocelowa = tempPoczatkowa * obecnaSkalaPodgrzania;
                if (temp < tempDocelowa && tempDocelowa > progChlodzenia) {
                    temp = tempDocelowa;
                    obecny = najlepszy; // wznowienie poszukiwań z najlepszego znanego punktu
                    bezPoprawy = 0;
                    liczbaPodgrzan++;
                    obecnaSkalaPodgrzania *= wspolczynnikPodgrzania;
                }
            }

            if (temp < progChlodzenia) {
                break;
            }
        }

        return najlepszy;
    }

}