//Name: Amelie Hockaday
/*Purpose: Use given charge table(including type of storage unit, first month charge, monthly rate, and yearly maximum) 
and user input of storage type and months to calculate cost for user to rent a storage unit; 
*/

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

int main(){

    //initialize variables
    int user_storage = 1;
    int user_months = 0;

    int first_month_rate = 0;
    int monthly_rate = 0;
    int yearly_max = 0;

    int user_charge = 0;
    int remainder_charge = 0;

    //Prompt user for storage type
    printf("Please select from four types of storage units: 1, 2, 3, and 4\n");
    printf("Enter storage selection:");
    scanf("%d", &user_storage);

    //Validate storage type
    if (user_storage<1|| user_storage>4){
        printf("Invalid selection. Select from 1 to 4.");
        exit(1);
    }

    //Prompt user for number of months
    printf("Enter months:");
    scanf("%d", &user_months);

    //Validate number of months
    if (user_months<0){
        printf("Invalid months.");
        exit(1);
    }

    //Match user storage type to payment plan: first month rate, monthly rate, and yearly max
    switch (user_storage) {
        case 1:
            first_month_rate = 0;
            monthly_rate = 40;
            yearly_max = 400;
            break;

        case 2:
            first_month_rate = 25;
            monthly_rate = 50;
            yearly_max = 500;
            break;

        case 3:
            first_month_rate = 40;
            monthly_rate = 100;
            yearly_max = 800;
            break;

        case 4:
            first_month_rate = 60;
            monthly_rate = 150;
            yearly_max = 1200;
            break;

    }
    
    //Calculate userCharge
    if (user_months == 0){
        user_charge = 0;

    } else if (user_months == 1) {
        user_charge = first_month_rate;
    
    } else if (user_months >= 12) {

        //Calculate cost for months that aren't grouped into a year
        remainder_charge = ((user_months % 12) * monthly_rate);

        //Charge yearly rate for remaining months, if the yearly rate is less than total charge paying monthly
        if (remainder_charge > yearly_max){
            remainder_charge = yearly_max;
        }

        user_charge = ((user_months / 12) * yearly_max) + remainder_charge;

    } else {
        //Calculate the user's charge for storage less than one year but more than one month
        user_charge = first_month_rate + (monthly_rate * (user_months - 1));

        //Charge yearly rate, if it is less than total charge paying monthly
        if (user_charge > yearly_max) {
            user_charge = yearly_max;
        }
    }

    //Display user charge
    printf("Charge($):%d\n", user_charge);

    return 0;
         
}
