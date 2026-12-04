#include "ch32fun.h"
#include "uart.h"

#include <stdio.h>

#define UART_LINE_CAPACITY 16
static void fill_pattern(char *pattern, const char *line, size_t length, size_t div, char *output)
{
    //memcpy(output, pattern, div); // fill first parts of the pattern
    size_t count = (length + div - 1)/div;
    for(size_t i = 0; i < count; i++){
        size_t offset = i * div;
        size_t remaining = length - offset;
        size_t copylen = remaining < div ? remaining : div;
        memmove(output + i*div, pattern, copylen);
    }
    output[length] = '\0';
}
static void process_line(const char *line)
{
    // detect length of line
    size_t length = 0;
    while(line[length] != '\0' && length < UART_LINE_CAPACITY)
        length++;
    // find the minimum replacement length
    size_t minreplength = length;

    //printf("Line %d,%s\r\n", (int)length, line);
    for(size_t div = length; div > 0; div--){
        char pat[length + 1] = {};
        memcpy(pat,line,div); // copy the first div characters of line into pat
        for(size_t i = 0; i < length; i ++){
            char cmp[length + 1] = {};
            //printf("pattern %d: %s\r\n", (int)div, pat);
            fill_pattern(pat, line, length, div, cmp); // fill the rest of the pattern with the first div characters
            if(cmp[i] != line[i] && line[i] != '?' && cmp[i] != '?'){ // if the character in the pattern doesn't match the character in the line and isn't a wildcard
                //printf("Pattern %d does not match line %s at %d\r\n", (int)div, line, (int)i);
                break;
            } else if (cmp[i] == '?' && line[i] != '?') { //if the 
                pat[i % div] = line[i]; // replace the wildcard with the character in the line
                if(i == length - 1){ // if we reached the end of the line and all characters matched
                    if(div < minreplength){
                        minreplength = div;
                    }
                }
            }
            else{
                if(i == length - 1){ // if we reached the end of the line and all characters matched
                    if(div < minreplength){
                        minreplength = div;
                    }
                }
            }
        }
        
        
    }

    printf("Minimum replacement length: %d\r\n", (int)minreplength);
}

int main(void)
{
	SystemInit();
	uart_init();

	char line[UART_LINE_CAPACITY];
	for(;;)
	{
		if(input(line, sizeof(line)) < 0)
		{
			printf("UART input failed\r\n");
			continue;
		}

		process_line(line);
	}
}


/*
for(size_t i = 0; i < length; i++){
            if(pat[i] != line[i] && pat[i] != '?' && line[i] != '?'){ // if the character in the pattern doesn't match the character in the line and isn't a wildcard
                printf("Pattern %d does not match line %s at %d\r\n", (int)div, line, (int)i);
                break;
            } else if (pat[i] == '?' && line[i] != '?') { //if the 
                pat[i] = line[i]; // replace the wildcard with the character in the line

            }
            else{
                if(i == length - 1){ // if we reached the end of the line and all characters matched
                    if(div < minreplength){
                        minreplength = div;
                    }
                }
            }
        }
            */