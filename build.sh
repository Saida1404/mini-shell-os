#!/usr/bin/env bash
set -e
gcc -std=c11 -Wall -Wextra -pedantic main.c -o mini_shell
echo "Build muvaffaqiyatli yakunlandi."
echo "Ishga tushirish: ./mini_shell"
