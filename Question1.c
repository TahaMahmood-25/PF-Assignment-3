#include <stdio.h>

float calculateRepayment (float loan, float rate, int years);

float calculateRepayment (float loan, float rate, int years) {
    float payment;
    static int year = 1;
    
    if (years == 0 || loan <= 0.0) {
        return 0;
    }

    float intrest = loan * (1.0 + rate);

    printf("Year: %d. Loan with intrest = %.2f \n", year, intrest);
    printf("Enter payement for this year \n");
    scanf("%f", &payment);

    float remaining = intrest - payment;
    printf("Remaining amound is %.2f", remaining);

    year++;

    float remainingYears = calculateRepayment(remaining, rate, years-1);
    return payment + remainingYears; 
}

int main() {
    float amount = calculateRepayment(100000.0, 0.05, 3);

    printf("Amound it %f", amount);
}

//discuss why recursion is suitable for such incremental calculations.
//Answer:
//Easy to track the loans because loan of current year is dependent on the previous loan;
//There is a clear base case because the function ends when load becomes 0 