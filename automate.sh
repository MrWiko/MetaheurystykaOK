#!/bin/bash

make run MODE=RELEASE << EOF
WczytajPlik
./ranked_instances/m10n200.txt
WyzarzanieST
2
10
8000
30
13000
15000
120
0.975
0.999
30
0.01
Exit
EOF

# make run MODE=RELEASE << EOF
# Generuj
# 4
# 20
# 2
# 15
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 6
# 40
# 3
# 25
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 8
# 60
# 4
# 35
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 10
# 80
# 5
# 45
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 12
# 100
# 6
# 60
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 14
# 120
# 7
# 75
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 16
# 140
# 8
# 90
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 18
# 160
# 9
# 110
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 20
# 180
# 10
# 130
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 22
# 200
# 11
# 150
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 24
# 220
# 12
# 175
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 26
# 240
# 13
# 200
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 28
# 260
# 14
# 225
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 30
# 280
# 15
# 250
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Generuj
# 32
# 300
# 16
# 280
# Zachlanny
# WyzarzanieST
# 2
# 10
# 8000
# 10
# 13000
# 15000
# 50
# 0.975
# 0.999
# 10
# 0.01
# Exit
# EOF

#!/bin/bash

# ================= KONFIGURACJA =================
# INSTANCES_DIR="./instances"   # ścieżka do folderu z instancjami (np. U_2_0050_10_0.txt)
# SOLUTIONS_DIR="./solutions"   # ścieżka do folderu z rozwiązaniami SOL_*.txt (może być ten sam)
# LOAD_CMD="Wczytaj"            # dokładna komenda w Twoim programie do wczytania pliku
# COUNT=13                      # liczba losowych instancji
# # ================================================

# if [ ! -d "$INSTANCES_DIR" ]; then
#     echo "Błąd: folder z instancjami '$INSTANCES_DIR' nie istnieje."
#     echo "Ustaw poprawną ścieżkę w zmiennej INSTANCES_DIR na górze skryptu."
#     exit 1
# fi

# # Wylosuj COUNT plików instancji (pomijając readme.txt i pliki SOL_*)
# mapfile -t FILES < <(
#     find "$INSTANCES_DIR" -maxdepth 1 -type f -name "*.txt" \
#         ! -iname "readme.txt" ! -name "SOL_*.txt" \
#     | shuf -n "$COUNT"
# )

# if [ "${#FILES[@]}" -eq 0 ]; then
#     echo "Błąd: nie znaleziono żadnych plików instancji w '$INSTANCES_DIR'."
#     exit 1
# fi

# echo "=== WYLOSOWANE INSTANCJE I ROZWIĄZANIA REFERENCYJNE (SOL) ==="
# echo "Lp | Plik instancji | m | n | LB | UB | Optymalne (1=tak)"

# idx=1
# for f in "${FILES[@]}"; do
#     base=$(basename "$f")
#     sol_path=""

#     # 1. Sprawdź wariant SOL_A_B_D_C_E.txt (zamienione n i m, jak w Twoim folderze)
#     if [[ "$base" =~ ^([^_]+)_([^_]+)_([^_]+)_([^_]+)_([^_]+)\.txt$ ]]; then
#         swapped="SOL_${BASH_REMATCH[1]}_${BASH_REMATCH[2]}_${BASH_REMATCH[4]}_${BASH_REMATCH[3]}_${BASH_REMATCH[5]}.txt"
#         if [ -f "$SOLUTIONS_DIR/$swapped" ]; then
#             sol_path="$SOLUTIONS_DIR/$swapped"
#         fi
#     fi

#     # 2. Jeśli nie znaleziono, sprawdź wariant SOL_A_B_C_D_E.txt (jak w readme.txt)
#     if [ -z "$sol_path" ] && [ -f "$SOLUTIONS_DIR/SOL_$base" ]; then
#         sol_path="$SOLUTIONS_DIR/SOL_$base"
#     fi

#     if [ -n "$sol_path" ]; then
#         # Odczytaj pierwsze 5 liczb z pliku SOL_ (działa zarówno gdy LB UB opt są w 1 linii, jak i w osobnych)
#         read -r m n lb ub opt < <(tr -d '\r' < "$sol_path" | tr '\n' ' ' | awk '{print $1, $2, $3, $4, $5}')
#         echo "$idx | $base | $m | $n | $lb | $ub | $opt"
#     else
#         echo "$idx | $base | ? | ? | BRAK_SOL | BRAK_SOL | ?"
#     fi
#     ((idx++))
# done
# echo "============================================================="
# echo ""

# # Wygeneruj strumień poleceń dla programu i uruchom make run MODE=RELEASE
# {
#     for f in "${FILES[@]}"; do
#         echo "$LOAD_CMD"
#         echo "$f"
#         echo "WyzarzanieST"
#         echo "2"
#         echo "10"
#         echo "8000"
#         echo "10"
#         echo "13000"
#         echo "15000"
#         echo "50"
#         echo "0.975"
#         echo "0.999"
#         echo "10"
#         echo "0.01"
#     done
#     echo "Exit"
# } | make run MODE=RELEASE