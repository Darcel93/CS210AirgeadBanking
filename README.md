# Airgead Banking Investment Calculator (CS 210 – Project Two)

**Author:** Darcel Sanders
**Course:** CS 210 – Programming Languages
**Language:** C++

## Project Files

| File | Purpose |
|------|---------|
| `AirgeadBankingApp.cpp` | Driver file. `main()` creates the objects, runs the input → report loop, and lets the user test new values. |
| `DataInput.h` / `DataInput.cpp` | Displays the "Data Input" screen, collects the four investment values, and validates every entry. |
| `InvestmentCalculator.h` / `InvestmentCalculator.cpp` | Stores the investment values and prints the two year-by-year reports (with and without monthly deposits). |
| `Pseudocode.txt` | My planning document written before coding. |

### Building and Running

```
g++ -std=c++11 -Wall AirgeadBankingApp.cpp DataInput.cpp InvestmentCalculator.cpp -o AirgeadBanking
./AirgeadBanking
```

---

## Reflection

### Summarize the project and what problem it was solving.

Airgead Banking is a fictional credit union that wanted a tool to teach its younger customers how compound interest grows an investment over time. The application asks the user for an initial investment, a monthly deposit, an annual interest rate, and a number of years. It then prints two reports: one showing how the initial investment grows on its own, and one showing how it grows when the monthly deposits are added. Each row shows the year-end balance and the interest earned that year, and the user can loop back and try different values to see how each change affects the result. Interest is compounded monthly using the formula from the functional requirements:

```
Interest = (Opening Amount + Deposited Amount) * ((Interest Rate / 100) / 12)
```

The problem being solved is really a communication problem: turning an abstract financial concept into something a person can experiment with and see for themselves.

### What did you do particularly well?

I think the strongest part of this project is the input validation. Instead of reading numbers directly with `cin >> value` (which fails and leaves the stream in a bad state if the user types a letter), I read every entry as a string with `getline` and convert it with `std::stod` or `std::stoi` inside a `try/catch` block. If the conversion throws, the program prints a friendly message and simply asks again. I also check for negative amounts and for a year count of zero or less, so the program never crashes and never produces a meaningless report.

I am also happy with how the two reports share one calculation engine. Rather than writing the month-by-month loop twice, both public report functions call a single private `displayReport(bool t_useMonthlyDeposit)` helper. The "without deposits" report just passes in `false`, which sets the deposit to zero. That kept the math in exactly one place, which made it much easier to verify and to fix when the output didn't line up with the expected values.

### Where could you enhance your code? How would these improvements make your code more efficient, secure, and so on?

A few improvements I would make in a future version:

- **Upper bounds on input.** Right now I only reject negative numbers. A user could type an interest rate of 5000% or 10,000 years. Adding sensible maximums would prevent overflow, absurd output, and a very long loop. This is a security and robustness improvement as much as a usability one.
- **Separate calculation from display.** `displayReport` both computes the numbers and prints them. If I pulled the math into a function that returns a vector of year-end results, I could unit test the calculation independently and reuse it for other outputs (a CSV export, a chart, a GUI). This would make the class more adaptable.
- **Avoid floating-point drift for money.** I used `double` for currency because the formula in the requirements uses decimals. For a production banking tool I would store amounts as integer cents or use a decimal type, so rounding errors do not accumulate over hundreds of months.
- **Use an initializer list in the constructor.** My constructor assigns each member inside the body. An initializer list is the more idiomatic C++ form and avoids default-constructing members before assigning them, which matters more as classes grow.
- **Header hygiene.** `InvestmentCalculator.h` takes `const char*` for the title in `printReportHeader`; `const std::string&` would be more consistent with `DataInput` and safer.

### Which pieces of the code did you find most challenging to write, and how did you overcome this? What tools or resources are you adding to your support network?

The hardest part was getting the interest calculation to match the expected output exactly. My first attempt added the deposit *after* calculating interest, which produced numbers that were close but wrong. I overcame this by slowing down and tracing a single month by hand on paper using the formula from the requirements, then comparing it line by line to my loop. That exercise is also what led me to track `yearlyInterest` separately and reset it every twelfth month instead of trying to derive it from the balances.

The second challenge was output formatting. Lining up the columns with `setw` was frustrating until I wrote the small `formatCurrency` helper that turns a number into a fixed-width string like `$3415.76` first, and *then* pads it. Formatting the string rather than the raw double made the columns behave predictably regardless of how large the balance got.

Resources I leaned on and will keep using: cppreference.com for the exact behavior of `std::stod`, `std::stoi`, and the `<iomanip>` manipulators; the course zyBooks material on classes and header guards; and the practice of writing pseudocode before code (my `Pseudocode.txt` is in this repository). I have also started using the compiler's warnings (`-Wall`) as a first-pass reviewer.

### What skills from this project will be particularly transferable to other projects or course work?

- **Designing with classes and separating concerns.** Splitting input handling from calculation from the driver is the same structure I will use in larger C++, Java, or Python projects.
- **Defensive input handling with exceptions.** The string → convert → `try/catch` pattern works in any language and in any program that takes user or file input.
- **Following a coding standard written by someone else.** The Airgead Banking standards document dictated naming (`m_` for members, `t_` for parameters), header guards, and comment style. Reading a style guide and applying it consistently is exactly what happens on a real team.
- **Planning with pseudocode and hand-tracing.** Working the formula on paper before trusting the code is a habit I will carry into every algorithm-heavy assignment.

### How did you make this program maintainable, readable, and adaptable?

- **Consistent naming conventions** from the Airgead standards: `m_` for private members, `t_` for parameters, and descriptive names like `getValidDouble` and `displayReportWithoutDeposits` so the purpose is clear without reading the body.
- **A comment header on every file and every function** explaining what it does and why, plus inline comments on the non-obvious lines (for example, why the yearly interest tracker is reset).
- **Named constants instead of magic numbers.** `MONTHS_PER_YEAR`, `REPORT_WIDTH`, and `COLUMN_WIDTH` live at the top of the file, so changing the layout or the compounding period is a one-line edit.
- **Minimal `main()`.** The driver only creates objects and calls their functions, so anyone reading the program can see the overall flow in a few lines and then dive into whichever class they care about.
- **A single shared calculation helper**, so any future fix to the interest formula automatically applies to both reports.
- **Header guards and `const` accessors**, which prevent duplicate-include errors and make it clear which functions can and cannot change object state.

Taken together, these choices mean someone could add a third report, change the compounding period, or swap the console output for a file with small, localized edits rather than a rewrite.
