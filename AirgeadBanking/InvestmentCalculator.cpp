/*
 * InvestmentCalculator.cpp
 *
 * Author: Darcel Sanders
 * Course: CS 210 - Programming Languages
 * Project Two: Airgead Banking Investment Calculator
 *
 * This file implements the InvestmentCalculator class declared in
 * InvestmentCalculator.h. Interest is compounded monthly using the
 * formula from the Airgead Banking functional requirements:
 *
 *     Interest = (Opening Amount + Deposited Amount) * ((Interest Rate / 100) / 12)
 */

#include <iostream>
#include <iomanip>
#include <sstream>
#include <string>

#include "InvestmentCalculator.h"

/*
 * formatCurrency
 * Helper that turns a number like 3415.758 into the text "$3415.76"
 * so that report columns line up no matter how large the value is.
 */
static std::string formatCurrency(double t_amount) {
    std::ostringstream stream;
    stream << "$" << std::fixed << std::setprecision(2) << t_amount;
    return stream.str();
}

// Number of months in one year, used to convert years to months
// and to divide the annual rate into a monthly rate.
const int MONTHS_PER_YEAR = 12;

// Width settings used to line up the report columns.
const int REPORT_WIDTH = 68;
const int COLUMN_WIDTH = 26;

/*
 * Constructor
 * Stores the user's investment values in the object's private data.
 */
InvestmentCalculator::InvestmentCalculator(double t_initialInvestment,
    double t_monthlyDeposit, double t_annualInterestRate, int t_numberOfYears) {
    m_initialInvestment = t_initialInvestment;
    m_monthlyDeposit = t_monthlyDeposit;
    m_annualInterestRate = t_annualInterestRate;
    m_numberOfYears = t_numberOfYears;
}

/*
 * Accessor functions
 * Allow other code to observe the stored values without changing them.
 */
double InvestmentCalculator::getInitialInvestment() const {
    return m_initialInvestment;
}

double InvestmentCalculator::getMonthlyDeposit() const {
    return m_monthlyDeposit;
}

double InvestmentCalculator::getAnnualInterestRate() const {
    return m_annualInterestRate;
}

int InvestmentCalculator::getNumberOfYears() const {
    return m_numberOfYears;
}

/*
 * printReportHeader
 * Prints the decorative title bar and column labels for a report.
 */
void InvestmentCalculator::printReportHeader(const char* t_title) const {
    std::string title = t_title;

    // Center the title inside the report width.
    int padding = (REPORT_WIDTH - static_cast<int>(title.length())) / 2;
    if (padding < 0) {
        padding = 0;
    }

    std::cout << std::string(padding, ' ') << title << std::endl;
    std::cout << std::string(REPORT_WIDTH, '=') << std::endl;
    std::cout << std::left << std::setw(8) << "Year"
        << std::right << std::setw(COLUMN_WIDTH) << "Year End Balance"
        << std::setw(COLUMN_WIDTH + 8) << "Year End Earned Interest" << std::endl;
    std::cout << std::string(REPORT_WIDTH, '-') << std::endl;
}

/*
 * displayReport
 * Core calculation loop shared by both reports. For every month the
 * interest is calculated on the opening balance plus that month's
 * deposit, then added to the balance. At the end of every 12th month
 * the year-end balance and the interest earned during that year are
 * printed as one row of the report.
 */
void InvestmentCalculator::displayReport(bool t_useMonthlyDeposit) const {
    // Choose the deposit amount for this report. The "without deposits"
    // report simply treats the monthly deposit as zero.
    double monthlyDeposit = 0.0;
    if (t_useMonthlyDeposit) {
        monthlyDeposit = m_monthlyDeposit;
    }

    // Convert the annual percentage rate into a monthly decimal rate.
    double monthlyRate = (m_annualInterestRate / 100.0) / MONTHS_PER_YEAR;

    // The opening balance starts at the initial investment amount.
    double balance = m_initialInvestment;

    // Tracks the interest earned within the current year only.
    double yearlyInterest = 0.0;

    int totalMonths = m_numberOfYears * MONTHS_PER_YEAR;

    // Loop through every month of the investment period.
    for (int month = 1; month <= totalMonths; ++month) {
        // Total = opening amount + deposited amount.
        double total = balance + monthlyDeposit;

        // Interest = (Opening Amount + Deposited Amount) * ((Rate/100)/12).
        double monthlyInterest = total * monthlyRate;

        // Closing balance = total + interest earned this month.
        balance = total + monthlyInterest;

        // Accumulate interest for the current year.
        yearlyInterest += monthlyInterest;

        // At the end of each year (every 12th month), print one row.
        if (month % MONTHS_PER_YEAR == 0) {
            int year = month / MONTHS_PER_YEAR;

            std::cout << std::left << std::setw(8) << year
                << std::right << std::setw(COLUMN_WIDTH) << formatCurrency(balance)
                << std::setw(COLUMN_WIDTH + 8) << formatCurrency(yearlyInterest)
                << std::endl;

            // Reset the yearly interest tracker for the next year.
            yearlyInterest = 0.0;
        }
    }

    std::cout << std::endl;
}

/*
 * displayReportWithoutDeposits
 * Prints the report showing growth from the initial investment alone.
 */
void InvestmentCalculator::displayReportWithoutDeposits() const {
    printReportHeader("Balance and Interest Without Additional Monthly Deposits");
    displayReport(false);
}

/*
 * displayReportWithDeposits
 * Prints the report showing growth with the user's monthly deposits.
 */
void InvestmentCalculator::displayReportWithDeposits() const {
    printReportHeader("Balance and Interest With Additional Monthly Deposits");
    displayReport(true);
}
