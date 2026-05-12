//Name: Amelie Hockaday
/*Purpose: Create code for a faulty juice machine in which users can enter coins and 
select a juice size. The price of the juice and user's change is calculated.
*/

#include <stdio.h>


int main(){

    //initialize variables
    int coin = 1;
    int total_coins = 0;
    int size;
    int price = 0;
    int change = 0;

    //Collect all of user's coins
    do {
        printf("Insert coins: ");
        scanf("%d", &coin);
        
        if (coin == 5 || coin == 10 || coin == 25) {
            total_coins += coin;
        }
    } while (coin != 0);

    //Match user size selection to price
    printf("Please select 1 for a small cup and 2 for a large cup: ");
    scanf("%d", &size);

    switch (size) {
        case 1:
            price = 75;
            break;
        case 2:
            price = 125;
            break;
        default:
        printf("Invalid selection.\n");
        return 1;

    }
    //Calculate user's change
    change = total_coins - price;

    //If user insterted exact change
    if (total_coins == price) {
        printf("Collect your juice and enjoy!\n");

    //If user inserted too much
    } else if (total_coins > price) {
        printf("Collect your juice and enjoy!\n");
        printf("Your change is %d cents. Collect your change at the bottom.\n", change);
    
    //If user didn't inserted too little change
    } else {
        printf("Insufficient amount.\n");
        printf("Your change is %d cents. Collect your change at the bottom.\n", total_coins);
    }
    return 0;

}