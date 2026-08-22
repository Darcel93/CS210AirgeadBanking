/*
 * AirgeadBankingApp.cpp
 *
 * Author: Darcel Sanders
 * Course: CS 210 - Programming Languages
 * Project Two: Airgead Banking Investment Calculator
 *
 * This is the driver file for the Airgead Banking investment application.
 * Per the Airgead Banking standards, main() contains minimal code: it
 * simply creates objects of the DataInput and InvestmentCalculator
 * classes and calls their functions. The loop lets the user test
 * different deposit amounts, interest rates, and lengths of time to see
 * how changes impact their investment growth.
 */

#include <iostream>
#include <string>

#include "DataInput.h"
#include "InvestmentCalculator.h"

int main() {
    bool keepRunning = true;

    while (keepRunning) {
        // Collect and validate the user's investment values.
        DataInput input;
        input.collectInput();

        // Build the calculator from the user's values.
        InvestmentCalculator calculator(
            input.getInitialInvestment(),
            input.getMonthlyDeposit(),
            input.getAnnualInterestRate(),
            input.getNumberOfYears());

        std::cout << std::endl;

        // Report 1: growth without additional monthly deposits.
        calculator.displayReportWithoutDeposits();

        // Report 2: growth with the user's monthly deposits.
        calculator.displayReportWithDeposits();

        // Let the user try different values to see how changes
        // impact investment growth (functional requirement 3).
        std::cout << "Would you like to test different values? (y/n): ";
        std::string answer;
        std::getline(std::cin, answer);

        if (answer != "y" && answer != "Y") {
            keepRunning = false;
        }

        std::cout << std::endl;
    }

    std::cout << "Thank you for using the Airgead Banking Investment Calculator!"
        << std::endl;

    return 0;
}
