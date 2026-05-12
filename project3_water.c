//Author: Amelie Hockaday
/*Purpose: Given a household's water usage in the last 10 months, 
calculate mean, calculate standard deviation, and identify whether this month's usage is an outlier.
*/

#include <stdio.h>
#include <math.h>

//define function to find average
double average(double usage[], int n) {
    double sum = 0.0;
    for(int i = 0; i < n; i++) {
        sum += usage[i];
    }
    return sum / n;
}
//define function to find standard deviation
double standard_deviation(double usage[], double avg, int n) {
    double sum_sq_dif = 0.0;  //sum_sq_dif represents the data point minus the average, then squared
    for(int i = 0; i < n; i++) {
        sum_sq_dif += (usage[i] - avg) * (usage[i] - avg);
    }
    return sqrt(sum_sq_dif / (n - 1));
}

int main() {
    double recent_usage;
    double usage_history[10];

    printf("Enter water usage for this month: ");
    scanf("%lf", &recent_usage);

    printf("Enter water usage for the last 10 months: ");
    for(int i = 0; i < 10; i++) {
        scanf("%lf", &usage_history[i]);
    }

    //use functions to find average and standard deviation of user's array
    double avg = average(usage_history, 10);
    double standard_dev = standard_deviation(usage_history, avg, 10);

    // determine if user's last month of water usage is an outlier
    if (recent_usage > avg + 2 * standard_dev) {
        printf("Unusual usage.\n");
    } else{
        printf("Normal usage.\n");
    }

    return 0;
}