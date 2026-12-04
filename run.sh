set -e
clang -O3 -march=native -flto  -Iinclude "$1/main.c" include/*.c -o main 
echo "Running $1"
./main