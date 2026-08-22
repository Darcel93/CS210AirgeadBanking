/*
 * DataInput.h
 *
 * Author: Darcel Sanders
 * Course: CS 210 - Programming Languages
 * Project Two: Airgead Banking Investment Calculator
 *
 * This header file declares the DataInput class, which displays the
 * Airgead Banking "Data Input" screen, collects the user's investment
 * values, and validates every entry.
 */

#ifndef AIRGEADBANKING_DATAINPUT_H_
#define AIRGEADBANKING_DATAINPUT_H_

#include <string>

class DataInput {
public:
    // Displays the data input screen and collects all values from the user.
    void collectInput();

    // Accessor (getter) functions for the collected values.
    double getInitialInvestment() const;
    double getMonthlyDeposit() const;
    double getAnnualInterestRate() const;
    int getNumberOfYears() const;

private:
    // Private member data uses the m_ prefix per the Airgead standards.
    double m_initialInvestment = 0.0;
    double m_monthlyDeposit = 0.0;
    double m_annualInterestRate = 0.0;
    int m_numberOfYears = 0;

    // Prompts until the user enters a valid positive real number.
    double getValidDouble(const std::string& t_prompt) const;

    // Prompts until the user enters a valid positive whole number.
    int getValidInt(const std::string& t_prompt) const;
};

#endif // AIRGEADBANKING_DATAINPUT_H_
