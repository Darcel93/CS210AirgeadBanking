/*
 * InvestmentCalculator.h
 *
 * Author: Darcel Sanders
 * Course: CS 210 - Programming Languages
 * Project Two: Airgead Banking Investment Calculator
 *
 * This header file declares the InvestmentCalculator class, which stores
 * the user's investment values and calculates year-end balances and
 * earned interest with and without additional monthly deposits.
 */

// #define guard prevents this header from being included more than once,
// per the Airgead Banking Standards document.
#ifndef AIRGEADBANKING_INVESTMENTCALCULATOR_H_
#define AIRGEADBANKING_INVESTMENTCALCULATOR_H_

class InvestmentCalculator {
public:
    // Constructor: sets all investment values when the object is created.
    // Parameters use the t_ prefix per the Airgead Banking standards.
    InvestmentCalculator(double t_initialInvestment, double t_monthlyDeposit,
        double t_annualInterestRate, int t_numberOfYears);

    // Accessor (getter) functions for observing the stored values.
    double getInitialInvestment() const;
    double getMonthlyDeposit() const;
    double getAnnualInterestRate() const;
    int getNumberOfYears() const;

    // Prints the report of year-end balances and earned interest
    // WITHOUT additional monthly deposits.
    void displayReportWithoutDeposits() const;

    // Prints the report of year-end balances and earned interest
    // WITH the user's additional monthly deposits.
    void displayReportWithDeposits() const;

private:
    // Private member data uses the m_ prefix per the Airgead standards.
    double m_initialInvestment;   // starting amount of the investment
    double m_monthlyDeposit;      // amount deposited each month
    double m_annualInterestRate;  // annual interest rate as a percentage
    int m_numberOfYears;          // number of years the investment grows

    // Shared helper that builds and prints one report table.
    // t_useMonthlyDeposit controls whether the monthly deposit is applied.
    void displayReport(bool t_useMonthlyDeposit) const;

    // Prints the decorative header row for a report table.
    void printReportHeader(const char* t_title) const;
};

#endif // AIRGEADBANKING_INVESTMENTCALCULATOR_H_
