#pragma once

#include <vector>
#include <iostream>

namespace algosPcmax {

    // Struktura przechowująca wynik algorytmu
    struct Wynik {
        std::vector<int> czas_pracy;       // czas pracy każdej maszyny
        std::vector<int> przydzial_zadan;  // indeks maszyny dla każdego zadania
        int cmax;                          // maksymalny czas (Cmax)
    };

    // Algorytm zachłanny dla problemu Pcmax
    // Przydziela zadania do maszyny o najmniejszym aktualnym obciążeniu
    Wynik zachlanny(int m, const std::vector<int>& p);

    // Algorytm symulowanego wyżarzania
    // kolejnosc - permutacja indeksów zadań (kolejność wrzucania na pierwszą wolną maszynę)
    // p - czasy trwania zadań
    // m - liczba maszyn
    Wynik symulacjaWyzarzania(int m, const std::vector<int>& p, double temp, double tempoChlodzenia, unsigned int iterations, double progChlodzenia);
    Wynik symulacjaWyzarzaniaBezposrednia(int m, const std::vector<int>& p, double temp, double tempoChlodzenia, unsigned int iterations, double progChlodzenia);

    // Oblicza Cmax dla danej kolejności zadań metodą list scheduling (zachłannie na pierwszą wolną maszynę)
    Wynik obliczWynik(int m, const std::vector<int>& p, const std::vector<int>& kolejnosc);

    // Tworzy nową kolejność zadań przez zamianę dwóch losowych pozycji
    std::vector<int> stworzRozwiazanie(const std::vector<int>& bazoweRozwiazanie);
}