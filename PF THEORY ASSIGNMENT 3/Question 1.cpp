#include <stdio.h>
#include <math.h>

// Base Case: stops when years are finished or loan becomes zero
// Recursive Case: add interest, subtract installment, then call function again for next year
// Recursion helps because each call carries the updated remaining loan into the next year's calculation
double calc(double rem, double rate, int yrs, double inst, int yr, double *paid) {
    if(rem <= 0.00001 || yrs <= 0) {
        return *paid;
    }

    double addInt = rem * (rate / 100.0);
    rem = rem + addInt;

    double payNow = inst;
    if(payNow > rem) payNow = rem;

    rem = rem - payNow;
    *paid += payNow;

    printf("Year-%d -> Loan left: %.2f\n", yr, (rem < 0.01 ? 0.0 : rem));

    return calc(rem, rate, yrs - 1, inst, yr + 1, paid);
}

int main() {
    double loan = 100000.0;
    double rate = 5.0;
    int yrs = 3;

    double inst = loan / yrs;
    double paid = 0.0;

    printf("Initial Loan: %.2f | Rate: %.2f%% | Duration: %d years\n\n", loan, rate, yrs);

    calc(loan, rate, yrs, inst, 1, &paid);

    printf("\nTotal amount paid = %.2f\n", paid);

    return 0;
}

