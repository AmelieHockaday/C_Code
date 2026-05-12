//Name: Amelie Hockaday
/*Purpose: Editing the existing password-validating code in order to validate 
that the user's password contains at least one lowercase and one uppercase letter
*/

#include <stdio.h>

// check if an input is a valid password: only alphabet or digit, 8 or more characters
int main()
{
	char ch;
	int is_valid = 1;
	int count =0;
	int has_upper = 0;
	int has_lower = 0;

    printf("Enter input: ");
	ch = getchar();
	
	while(ch != '\n'){
	   if(!((ch >='a'&& ch<='z') ||(ch>='A'&&ch<='Z') || (ch>='0' && ch<='9')))
		is_valid = 0;	
	

	//Verify password has at least one uppercase and one lowercase letter
	if (ch >= 'A' && ch <= 'Z') {
		has_upper = 1;
	}
	if (ch >= 'a' && ch <= 'z') {
		has_lower = 1;
	}

		count++;
		ch = getchar();
	}
	//Validate all conditions
	if(count <8 || has_upper == 0 || has_lower == 0) {
		is_valid = 0; 
	}

	if(is_valid) printf("Valid");
	else printf("Invalid");
		
	return 0;
}
