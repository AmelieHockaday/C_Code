//Author: Amelie Hockaday
/*Purpose: Read student scores from CSV file, assign each student to a skill level based on points, 
and save the results with levels added to result.csv*/

#include <stdio.h>
#include <string.h>

#define STUDENT_MAX 1000
#define LEN_MAX 100

struct student {
    char first[LEN_MAX];
    char last[LEN_MAX];
    int points;
    int level;
};

void assign_level(struct student list[], int n) {
    for (int i = 0; i < n; i++) {
        if (list[i].points >= 0 && list[i].points <=50)
            list[i].level = 1;
        else if (list[i].points >= 51 && list[i].points <= 95)
            list[i].level = 2;
        else
            list[i].level = 3;
    }
}

void read_file(char str[], int n) {
    int ch, i = 0;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        if (i < n-1)
            str[i++] = ch;
    }
    str[i] = '\0';
}

int main(void) {
    struct student students[STUDENT_MAX];
    char input_filename[200];
    FILE *input, *output;
    int count = 0;

    printf("Enter file name: ");
    read_file(input_filename, 200);

    if (strlen(input_filename) == 0) {
        printf("Error: No file name entered.\n");
        return 1;
    }
    input = fopen(input_filename, "r");
    if (input == NULL) {
        printf("Error: Cannot open file %s\n", input_filename);
        return 1;
    }

while (fscanf(input, "%[^,], %[^,], %d\n",
                students[count].first,
                students[count].last,
                &students[count].points) == 3) {
    count++;
    if(count >= STUDENT_MAX)
                break;
            }

fclose(input);

assign_level(students, count);
output = fopen("result.csv", "w");
if (output == NULL) {
    printf("Error: Cannot create result.csv\n");
    return 1;

}

for (int i = 0; i < count; i++) {
    fprintf (output, "%s, %s, %d, %d\n",
            students[i].first,
            students[i].last,
            students[i].points,
            students[i].level);
}
fclose(output);

printf("Output file: result.csv\n");
return 0;
}