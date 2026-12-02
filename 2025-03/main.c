#include <stdio.h>
#include <stdlib.h>

typedef char Line[256];

typedef struct {
    int first;
    int firstPos;
    int second;
    int secondPos;
    int third;
    int thirdPos;
} Stack;

int main() {
    //read all lines from input.txt
    Line lines[210]; //assuming a maximum of 1000 lines in input.txt

    int line_count = 0;


    FILE *file = fopen("2025-03/testput.txt", "r");
    if (!file) {
        perror("Failed to open input.txt");
        return 1;
    }
    while (fgets(lines[line_count], sizeof(lines[line_count]), file)) {
        line_count++;
    }
    fclose(file);


    for (int i = 0; i < line_count; i++) { //only process the first line for now. replace with line_count to process all lines
        Stack stack = {lines[i][0],0, lines[i][1],1}; //initialize the stack with first two values
        int result;
        for (int j = 2; j < 256; j++) {
            if(lines[i][j] == '\0' || lines[i][j] == '\n') {
                break;
            }

            stack.second = lines[i][j];
            stack.secondPos = j;

            if(lines[i][j-1] > stack.first) {
                stack.first = lines[i][j-1];
                stack.firstPos = j-1;
            }

            result = (stack.first - '0') * 10 + (stack.second - '0');

        }
        printf("Result for line %d: %d\n", i, result);
    }
    return 0;
}



/*
if(lines[i][j] == '\0' || lines[i][j] == '\n') {
                break;
            }

            // maximize the second digit
            if(lines[i][j] > stack.second) {
                stack.second = lines[i][j];
                stack.secondPos = j;
            }
            // check if the first digit can now take the second digit's old value
            if(lines[i][j] > stack.first) {
                if(j < stack.secondPos) { // only update the first digit if it comes before the second digit
                    stack.first = lines[i][j];
                    stack.firstPos = j;
                }
            }

            // track a 3rd digit ahead of the 2nd digit in case 2nd-3rd digit combination is greater than 1-2 combination
            if(lines[i][j] > stack.third) {
                if(j > stack.secondPos) { // only update the third digit if it comes after the second digit
                    stack.third = lines[i][j];
                    stack.thirdPos = j;
                }
            }


            int value12 = (stack.first - '0') * 10 + (stack.second - '0');
            int value23 =  (stack.second - '0') * 10 + (stack.third - '0');
            printf("Current value 1-2: %d\n", value12);
            printf("Current value 2-3: %d\n", value23);
            if(value23 > value12 && stack.thirdPos > stack.secondPos) {
                result = value23;
            } else {
                result = value12;
            }
*/