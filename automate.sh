#!/bin/bash

make run MODE=RELEASE << EOF
WczytajPlik
./ranked_instances/m50n1000.txt
WyzarzanieST
2
10
8000
30
4500
6500
30
0.998
0.9992
30
0.01
Exit
EOF