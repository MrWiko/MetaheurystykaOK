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


