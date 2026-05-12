//Author: Amelie Hockaday
/*Purpose: Prompt user for array length and terms, check whether array is increasing 
and if each term is indivisible by it's preceding term, and display result.
*/

#include <stdio.h>

int main() {

    int n;

    printf("Enter the length of the input array: ");
    scanf("%d", &n);

    int arr[n];

    printf("Enter the array elements: ");
    for(int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    //assume conditions are valid
    int valid = 1;
    //check if the array is increasing and that each term is indivisible by it's preceding number
    for (int i = 1; i < n; i++){
        if(arr[i] <= arr[i-1] || arr[i] % arr[i-1] == 0){
            valid = 0;
            break;
        }
    }

    if (valid) {
        printf("Output: yes\n");
    } else {
        printf("Output: no\n");
    }

    return 0;

}