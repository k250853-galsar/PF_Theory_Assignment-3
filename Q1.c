#include <stdio.h>

void calculateRepayment(double loan, double interestRate, int years){
    if(years <= 0 || loan <= 0){
        printf("Loan fully repaid or invalid duration.\n");
        return;
    }
    
    double annualPayment = loan / years;
    double remainingLoan = loan * (1 + interestRate / 100) - annualPayment;    
    printf("Year %d: Remaining loan = %.2f\n", years, remainingLoan);
    calculateRepayment(remainingLoan, interestRate, years - 1);
}

void calculateRepaymentExtended(double loan, double interestRate, int years, double extraPayment) {
    if(years <= 0 || loan <= 0){
        printf("Loan fully repaid.\n");
        return;
    }
    
    double annualPayment = loan / years + extraPayment;
    double remainingLoan = loan * (1 + interestRate / 100) - annualPayment;
    
    if(remainingLoan < 0) remainingLoan = 0;
    
    printf("Year %d: Remaining loan = %.2f (Extra payment: %.2f)\n", 
           years, remainingLoan, extraPayment);
    
    calculateRepaymentExtended(remainingLoan, interestRate, years - 1, extraPayment);
}

int main(){
    printf("=== Basic Loan Repayment Schedule ===\n");
    calculateRepayment(100000, 5, 3);
    printf("\n=== Extended Loan Repayment with Extra Payments ===\n");
    calculateRepaymentExtended(100000, 5, 3, 5000);
    
    return 0;
}
