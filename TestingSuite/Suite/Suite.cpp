#include "Suite.h"
#include <iostream>
#include <iomanip>

#ifdef _WIN32
#include <windows.h>
static void enableAnsi()
{
    static bool done = false;
    if (done) return;
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (GetConsoleMode(h, &mode))
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    done = true;
}
#else
static void enableAnsi() {}
#endif

void Suite::printAnalysis()
{
    enableAnsi();   // let modern Windows consoles interpret the color codes

    const char* RESET  = "\033[0m";
    const char* GREEN  = "\033[32m";
    const char* RED    = "\033[31m";
    const char* YELLOW = "\033[33m";
    const char* BOLD   = "\033[1m";
    const char* CYAN   = "\033[36m";

    // tally (un-run tests count as neither pass nor fail)
    m_numOfTests = static_cast<int>(m_testField.size());
    m_passed     = 0;
    m_failures   = 0;
    int unknown  = 0;

    for (auto& e : m_testField)
    {
        if (!e.isRan)       { unknown++;    continue; }
        if (e.isPassed)        m_passed++;
        else                   m_failures++;
    }

    const int wIdx = 4, wName = 28, wRes = 8, wMsg = 32;
    const int inner = wIdx + wName + wRes + wMsg;

    auto rule = [&] { std::cout << '+' << std::string(inner + 1, '-') << "+\n"; };

    auto clip = [](std::string s, int w) {
        if (static_cast<int>(s.size()) > w - 1) s = s.substr(0, w - 4) + "...";
        return s;
        };

    // colored, width-correct cell (pads with plain spaces after the reset)
    auto cell = [](const std::string& text, const char* color, int w) {
        std::cout << color << text << "\033[0m";
        for (int k = static_cast<int>(text.size()); k < w; ++k) std::cout << ' ';
        };

    // colored full-width line (title / summary)
    auto fullLine = [&](const std::string& text, const char* color) {
        std::cout << "| " << color << text << RESET;
        for (int k = static_cast<int>(text.size()); k < inner; ++k) std::cout << ' ';
        std::cout << "|\n";
        };

    // title bar
    rule();
    fullLine(m_name + "  (priority " + std::to_string(m_priority) + ")",
        std::string(BOLD).append(CYAN).c_str());
    rule();

    // column headers (plain)
    std::cout << "| " << std::left
        << std::setw(wIdx)  << "#"
        << std::setw(wName) << "Test"
        << std::setw(wRes)  << "Result"
        << std::setw(wMsg)  << "Message"
        << "|\n";
    rule();

    // rows
    if (m_testField.empty())
    {
        fullLine("(no tests registered)", YELLOW);
    }
    else
    {
        int i = 1;
        for (auto& e : m_testField)
        {
            std::string status;
            const char* color;
            if      (!e.isRan)   { status = "UNKNOWN"; color = YELLOW; }
            else if (e.isPassed) { status = "PASS";    color = GREEN;  }
            else                 { status = "FAIL";    color = RED;    }

            std::cout << "| " << std::left
                << std::setw(wIdx)  << i++
                << std::setw(wName) << clip(e.name, wName);
            cell(status, color, wRes);
            std::cout << std::left << std::setw(wMsg) << clip(e.message, wMsg)
                << "|\n";
        }
    }
    rule();

    // summary
    std::string summary = "Passed "   + std::to_string(m_passed)
        + " / "       + std::to_string(m_numOfTests)
        + "    Failed "  + std::to_string(m_failures)
        + "    Unknown " + std::to_string(unknown);
    fullLine(summary, BOLD);
    rule();
    std::cout << "\n";
}