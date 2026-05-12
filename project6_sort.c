//Author: Amelie Hockaday
/*Purpose: Sorts items in a grocery list read from a seperate file, then writes the sorted items to another file
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ITEM_MAX 1000
#define LENGTH_MAX 101

//modified function to sort an array of string
void selection_sort (char items[][LENGTH_MAX], int n) {
    int i, j, index_min;
    char temp[LENGTH_MAX];

    for (i = 0; i < n-1; i++){
        index_min = i;
        for (j = i + 1; j < n; j++) {
            if (strcmp(items[j], items[index_min]) < 0) {
                index_min = j;
            }
        }
        //swap items
        strcpy(temp, items[i]);
        strcpy(items[i], items[index_min]);
        strcpy(items[index_min], temp);

    }
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Usage: %s input_file output_file\n", argv[0]);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("Error opening input file");
        return 1;
    }

    char items[ITEM_MAX][LENGTH_MAX];
    int count = 0;

    //read input file
    while (fscanf(input, "%100s", items[count]) == 1) {
        count++;
        if (count >= ITEM_MAX) break;
    }
    fclose(input);

    //sort items in input files
    selection_sort(items,count);

    //write items to output file
    FILE *output = fopen(argv[2], "w");
    if (output == NULL) {
        perror("Error opening output file");
        return 1;
    }
    for (int i = 0; i < count; i++) {
        fprintf(output, "%s\n", items[i]);
    }
    fclose(output);

    return 0;
}