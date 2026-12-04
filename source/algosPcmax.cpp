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

        // Startowa kolejność: 0, 1, 2, ..., n-1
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
}
