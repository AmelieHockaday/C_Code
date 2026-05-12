//Author: Amelie Hockaday
/*Purpose: Modify existing code to calculate mean, calculate standard deviation, 
and identify whether this month's usage is an outlier, using pointers.
*/

#include <stdio.h>
#include <math.h>

#define MONTHS 10

//modified function to calculate average using pointers
double average(double *usage, int n) {
    double sum = 0.0;
    double *ptr = usage;

    for(int i = 0; i < n; i++) {
        sum += *(ptr + i);
    }
    return sum / n;
}
//modified function to find standard deviation using pointers
double standard_deviation(double *usage, double avg, int n) {
    double sum_sq_dif = 0.0;  //sum_sq_dif represents the data point minus the average, then squared
    double *ptr = usage;

    for(int i = 0; i < n; i++) {
        double dif = *(ptr + i) - avg;
        sum_sq_dif += dif * dif;
    }
    return sqrt(sum_sq_dif / n);
}

int main() {
    double recent_usage;
    double usage_history[MONTHS];

    printf("Enter water usage for this month: ");
    scanf("%lf", &recent_usage);

    printf("Enter water usage for the last 10 months: ");
    for(int i = 0; i < MONTHS; i++) {
        scanf("%lf", &usage_history[i]);
    }

    //use functions to find average and standard deviation of user's array
    double avg = average(usage_history, MONTHS);
    double standard_dev = standard_deviation(usage_history, avg, MONTHS
    );

    // determine if user's last month of water usage is an outlier
    if (recent_usage > avg + 2 * standard_dev) {
        printf("Unusual usage.\n");
    } else{
        printf("Normal usage.\n");
    }

    return 0;
}