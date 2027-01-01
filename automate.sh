#!/bin/bash

make run MODE=RELEASE << EOF
WczytajPlik
./ranked_instances/m25.txt
WyzarzanieST
2
10
100
30
12500
18500
30
0.9998 
0.99993
30
0.01
Exit
EOF


