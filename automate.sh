#!/bin/bash

make run MODE=RELEASE << EOF
WczytajPlik
./ranked_instances/m10n200.txt
WyzarzanieST
2
75
400
10
40000
80000
10
0.9998
0.99993
10
0.01
Exit
EOF


