#!/bin/bash
# Lance valgrind sans afficher les file descriptors
valgrind -q --leak-check=full --show-leak-kinds=all --track-origins=yes --trace-children=yes --suppressions=./ignore_leak_readline ./MINI
EOF
chmod +x test_valgrind.sh
