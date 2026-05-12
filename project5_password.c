//Name: Amelie Hockaday
/*Purpose: Edit password validating password inputed as a command-line.
The password must have only letters and digits, 8 characters at least, and at least one upper and lower case.
*/

#include <stdio.h>
#include <string.h>
#include <ctype.h>

// check if an input is a valid password: only alphabet or digit, 8 or more characters
int main(int argc, char *argv[]) {
    //validate number of arguments
	if (argc != 2) {
        printf("Invalid number of arguments\n");
        return 1;
    }
    
    char *input = argv[1];

	int is_valid = 1;
	int count =0;
	int has_upper = 0;
	int has_lower = 0;

    int length = strlen(input);

    for (int i = 0; i < length; i++) {
        char ch = input[i];

        if (!isalnum(ch)) {
            is_valid = 0;
            break;
        }
        if (isupper(ch)) has_upper = 1;
        if (islower(ch)) has_lower = 1;
    }

    //Validate all conditions
    if (length < 8 || !has_upper || !has_lower) {
        is_valid = 0;
    }
    if (is_valid) 
        printf("Valid\n");
    else
        printf("Invalid\n");

    return 0;
}
