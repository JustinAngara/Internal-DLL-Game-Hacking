#include "Suite.h"
#include <iostream>
#include <iomanip>
#include <sstream>
#include <fstream>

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

// Builds the whole table into a string. Color codes are included only
// when useColor is true, so the same layout serves console and disk.
std::string Suite::buildAnalysis(bool useColor)
{
    const char* RESET  = useColor ? "\033[0m"  : "";
    const char* GREEN  = useColor ? "\033[32m" : "";
    const char* RED    = useColor ? "\033[31m" : "";
    const char* YELLOW = useColor ? "\033[33m" : "";
    const char* BOLD   = useColor ? "\033[1m"  : "";
    const char* CYAN   = useColor ? "\033[36m" : "";

    m_numOfTests = static_cast<int>(m_testField.size());
    m_passed = 0; m_failures = 0;
    int unknown = 0;
    for (auto& e : m_testField)
    {
        if (!e.isRan)       { unknown++;    continue; }
        if (e.isPassed)        m_passed++;
        else                   m_failures++;
    }

    const int wIdx = 4, wName = 28, wRes = 8, wMsg = 32;
    const int inner = wIdx + wName + wRes + wMsg;

    std::ostringstream os;

    auto rule = [&] { os << '+' << std::string(inner + 1, '-') << "+\n"; };

    auto clip = [](std::string s, int w) {
        if (static_cast<int>(s.size()) > w - 1)
            s.replace(static_cast<size_t>(w - 4), std::string::npos, "...");
        return s;
        };

    auto cell = [&](const std::string& text, const char* color, int w) {
        os << color << text << RESET;
        for (int k = static_cast<int>(text.size()); k < w; ++k) os << ' ';
        };

    auto fullLine = [&](const std::string& text, const std::string& color) {
        os << "| " << color << text << RESET;
        for (int k = static_cast<int>(text.size()); k < inner; ++k) os << ' ';
        os << "|\n";
        };

    rule();
    fullLine(m_name + "  (priority " + std::to_string(m_priority) + ")",
        std::string(BOLD) + CYAN);
    rule();

    os << "| " << std::left
        << std::setw(wIdx)  << "#"
        << std::setw(wName) << "Test"
        << std::setw(wRes)  << "Result"
        << std::setw(wMsg)  << "Message"
        << "|\n";
    rule();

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
            if      (!e.isRan)  { status = "UNKNOWN"; color = YELLOW; }
            else if (e.isPassed) { status = "PASS";    color = GREEN;  }
            else                 { status = "FAIL";    color = RED;    }

            os << "| " << std::left
                << std::setw(wIdx)  << i++
                << std::setw(wName) << clip(e.name, wName);
            cell(status, color, wRes);
            os << std::left << std::setw(wMsg) << clip(e.message, wMsg) << "|\n";
        }
    }
    rule();

    std::string summary = "Passed "    + std::to_string(m_passed)
        + " / "        + std::to_string(m_numOfTests)
        + "    Failed "  + std::to_string(m_failures)
        + "    Unknown " + std::to_string(unknown);
    fullLine(summary, BOLD);
    rule();
    os << "\n";

    // Full SDET-style spec (steps + expected per case) in the saved report only,
    // so the console stays a compact table.
    if (!useColor && !m_testField.empty())
    {
        os << m_name << " - test specifications\n";
        os << std::string(inner + 2, '=') << "\n\n";
        int j = 1;
        for (auto& e : m_testField)
        {
            std::string status = !e.isRan ? "UNKNOWN" : (e.isPassed ? "PASS" : "FAIL");
            os << "[" << j++ << "] " << e.name << "   (" << status << ")\n";
            os << "    Steps:\n";
            if (e.steps.empty())
                os << "      (not documented)\n";
            else
                for (auto& step : SplitSteps(e.steps))
                    os << "      " << step << "\n";
            os << "    Expected: " << (e.expected.empty() ? std::string("(not documented)") : e.expected) << "\n\n";
        }
    }

    return os.str();
}

void Suite::doAnalysis()
{
    m_analysisOutput = buildAnalysis(false);   // plain text, stored for saving
}

void Suite::printAnalysis()
{
    doAnalysis();                 // refresh the stored copy
    enableAnsi();
    std::cout << buildAnalysis(true);   // colored to console
}

void Suite::saveAnalysis()
{
    doAnalysis();                 // ensure it's current before writing

    std::string file = m_name + "_analysis.txt";
    for (char& c : file) if (c == ' ') c = '_';

    std::ofstream out(file);
    if (!out) { std::cerr << "Could not write " << file << "\n"; return; }
    out << m_analysisOutput;
    std::cout << "Saved analysis to " << file << "\n";
}