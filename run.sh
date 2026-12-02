set -e
clang -Iinclude "$1/main.c" include/*.c -o main
echo "Running $1"
./main