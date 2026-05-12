//Name: Amelie Hockaday
/*Purpose: Given an 8-digit date and a phrase, encrypt a message by shifting each letter by it's corresponding number.
*/

#include <stdio.h>
#include <string.h>

#define MAX 999

//define function to read user input using pointer
void read_line(char *str) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
        *str++ = ch;
    }
    *str = '\0';
}

//define function to encrypt message using pointer arithmetic
void encrypt(char *message, char *encrypted_message, int *date, int n) {
    char *m_ptr = message;
    char *e_ptr = encrypted_message;
    int *d_ptr = date;
    int count = 0;

    while (*m_ptr != '\0') {
        if (*m_ptr >= 'A' && *m_ptr <= 'Z') {
            int shift = *(d_ptr + (count % n));
            *e_ptr = ((*m_ptr - 'A' + shift) % 26) + 'A';
            count++;

        } else if (*m_ptr >= 'a' && *m_ptr <= 'z') {
            int shift = *(d_ptr + (count % n));
            *e_ptr = ((*m_ptr - 'a' + shift) % 26) + 'a';
            count++;

        } else {
            *e_ptr = *m_ptr; //digits do not change
        }

        m_ptr++;
        e_ptr++;

    }

    *e_ptr = '\0';
}

int main() {
    char user_message[MAX];
    char encrypted[MAX];
    int date[8];

    printf("Enter the message: ");
    read_line(user_message);

    printf("Enter date in the format of 8 digits: ");
    
    for (int i = 0; i < 8; i++) {
        scanf("%1d", &date[i]);
    }
    encrypt (user_message, encrypted, date, 8);
    printf("%s\n", encrypted);

    return 0;
}