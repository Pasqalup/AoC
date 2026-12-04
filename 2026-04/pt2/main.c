#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define LINE_CAPACITY 2000

static FILE *open_input_file(void)
{
    FILE *file = fopen("2026-04/pt2/4.txt", "r");
    if (!file) {
		fprintf(stderr, "Failed to open input.txt\n");
    }
    return file;
}

static int load_lines(FILE *file, char ***lines, size_t *line_count)
{
    char buffer[LINE_CAPACITY + 3];
    size_t capacity = 0;

    *lines = NULL;
    *line_count = 0;
    while (fgets(buffer, sizeof(buffer), file)) {
        size_t length = strcspn(buffer, "\r\n");
        if (length >= LINE_CAPACITY) {
            fprintf(stderr, "Input line exceeds %d characters\n", LINE_CAPACITY - 1);
            return -1;
        }

        if (*line_count == capacity) {
            size_t new_capacity = capacity ? capacity * 2 : 16;
            char **new_lines = realloc(*lines, new_capacity * sizeof(**lines));
            if (!new_lines) {
                perror("Failed to allocate input lines");
                return -1;
            }
            *lines = new_lines;
            capacity = new_capacity;
        }

        (*lines)[*line_count] = malloc(length + 1);
        if (!(*lines)[*line_count]) {
            perror("Failed to allocate input line");
            return -1;
        }
        memcpy((*lines)[*line_count], buffer, length);
        (*lines)[*line_count][length] = '\0';
        (*line_count)++;
    }

    if (ferror(file)) {
        perror("Failed to read input.txt");
        return -1;
    }
    return 0;
}

static void free_lines(char **lines, size_t line_count)
{
    for (size_t i = 0; i < line_count; i++) {
        free(lines[i]);
    }
    free(lines);
}



static void fill_pattern(char *pattern, const char *line, size_t length, size_t div, char *output)
{
    (void)line;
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
    while(line[length] != '\0' && length < LINE_CAPACITY)
        length++;
    // find the minimum replacement length
    size_t minreplength = length;
	printf("length: %d\n", (int)length);

    //printf("Line %d,%s\n", (int)length, line);
    for(size_t div = length; div > 0; div--){
        char pat[length + 1] = {};
        memcpy(pat,line,div); // copy the first div characters of line into pat
        for(size_t i = 0; i < length; i ++){
            char cmp[length + 1] = {};
            //printf("pattern %d: %s\n", (int)div, pat);
            fill_pattern(pat, line, length, div, cmp); // fill the rest of the pattern with the first div characters
            if(cmp[i] != line[i] && line[i] != '?' && cmp[i] != '?'){ // if the character in the pattern doesn't match the character in the line and isn't a wildcard
                //printf("Pattern %d does not match line %s at %d\n", (int)div, line, (int)i);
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

    printf("Minimum replacement length: %d\n", (int)minreplength);
}

int main(void)
{
    FILE *file = open_input_file();
    if (!file) {
        perror("Failed to open input.txt");
        return 1;
    }

    char **lines;
    size_t line_count;
    if (load_lines(file, &lines, &line_count) < 0) {
        fclose(file);
        free_lines(lines, line_count);
        return 1;
    }
    fclose(file);
	size_t line_length = 0;
    for (size_t i = 0; i < line_count; i++) {
		line_length += strlen(lines[i]);
    }
	char *line = malloc(line_length + 1);
	if (!line) {
		perror("Failed to allocate combined input");
		free_lines(lines, line_count);
		return 1;
	}
	size_t offset = 0;
	for (size_t i = 0; i < line_count; i++) {
		size_t length = strlen(lines[i]);
		memcpy(line + offset, lines[i], length);
		offset += length;
	}
	line[offset] = '\0';
	printf("Line: %s\n", line);


	process_line(line);


	free(line);
    free_lines(lines, line_count);
    return 0;
}