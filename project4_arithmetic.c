//Author: Amelie Hockaday
/*Purpose: Given user's sequence elements and length, determine if the sequence is arithmetic
using pointers in functions.
*/

#include <stdio.h>

//define function to check if sequence is arithmetic
int is_ari_seq(int *sequence, int n) {
    if (n < 2){
        return 1; //a sequence with 0 or 1 elements is arithmetic
    }

    int *ptr = sequence;
    int dif = *(ptr + 1) - *(ptr); //difference first difference between elements

    for (int i = 2; i < n; i++){
        if (*(ptr + i) - *(ptr + i - 1) != dif) {
            return 0; //if each difference is not the same, the sequence is not arithmetic
        }
    }

    return 1; //all differences match and the sequence is arithmetic
}

int main() {
    int n;

    printf("Enter length of the sequence: ");
    scanf("%d", &n);

    int sequence[n];

    printf("Enter numbers of the sequence: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &sequence[i]);
    }

    if (is_ari_seq(sequence, n)) {  //if is_ari_sequence returns 1 when given the user's sequence and length, then the if statement is performed
        printf("yes\n");
    } else {
        printf("no\n");
    }
    return 0;
}