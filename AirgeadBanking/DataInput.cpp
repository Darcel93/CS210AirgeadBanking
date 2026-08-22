/*
 * DataInput.cpp
 *
 * Author: Darcel Sanders
 * Course: CS 210 - Programming Languages
 * Project Two: Airgead Banking Investment Calculator
 *
 * This file implements the DataInput class declared in DataInput.h.
 * User entries are read as text and converted with std::stod / std::stoi
 * inside try/catch blocks so that bad input (letters, symbols, negative
 * numbers) never crashes the program; instead the user is asked again.
 */

#include <iostream>
#include <string>
#include <stdexcept>

#include "DataInput.h"

/*
 * getValidDouble
 * Repeatedly prompts the user until they enter a positive real number.
 * try/catch allows the program to recover gracefully from bad input.
 */
double DataInput::getValidDouble(const std::string& t_prompt) const {
    double value = 0.0;
    bool isValid = false;

    while (!isValid) {
        std::cout << t_prompt;

        std::string userEntry;
        std::getline(std::cin, userEntry);

        try {
            // stod throws an exception if the text is not a number.
            value = std::stod(userEntry);

            if (value < 0.0) {
                // Negative money values do not make sense here.
                std::cout << "Please enter a positive number." << std::endl;
            }
            else {
                isValid = true;
            }
        }
        catch (const std::exception&) {
            // Exit gracefully from the bad entry and ask again.
            std::cout << "Invalid entry. Please enter a number." << std::endl;
        }
    }

    return value;
}

/*
 * getValidInt
 * Repeatedly prompts the user until they enter a positive whole number.
 */
int DataInput::getValidInt(const std::string& t_prompt) const {
    int value = 0;
    bool isValid = false;

    while (!isValid) {
        std::cout << t_prompt;

        std::string userEntry;
        std::getline(std::cin, userEntry);

        try {
            // stoi throws an exception if the text is not a whole number.
            value = std::stoi(userEntry);

            if (value <= 0) {
                std::cout << "Please enter a whole number greater than zero." << std::endl;
            }
            else {
                isValid = true;
            }
        }
        catch (const std::exception&) {
            std::cout << "Invalid entry. Please enter a whole number." << std::endl;
        }
    }

    return value;
}

/*
 * collectInput
 * Displays the Data Input screen from the functional requirements and
 * fills the object's member data with validated user values.
 */
void DataInput::collectInput() {
    std::cout << "**********************************" << std::endl;
    std::cout << "*********** Data Input ***********" << std::endl;

    m_initialInvestment = getValidDouble("Initial Investment Amount: $");
    m_monthlyDeposit = getValidDouble("Monthly Deposit: $");
    m_annualInterestRate = getValidDouble("Annual Interest: %");
    m_numberOfYears = getValidInt("Number of years: ");

    // Give the user a way to see the data before the reports display.
    std::cout << "Press Enter to continue . . ." << std::endl;
    std::cin.get();
}

/*
 * Accessor functions
 */
double DataInput::getInitialInvestment() const {
    return m_initialInvestment;
}

double DataInput::getMonthlyDeposit() const {
    return m_monthlyDeposit;
}

double DataInput::getAnnualInterestRate() const {
    return m_annualInterestRate;
}

int DataInput::getNumberOfYears() const {
    return m_numberOfYears;
}
