#include "Interactive.h"

#include <Windows.h>
#include <string>
#include <vector>
#include <sstream>

namespace
{
    // ---- console attributes ------------------------------------------------
    const WORD ATTR_DEFAULT = FOREGROUND_RED   | FOREGROUND_GREEN | FOREGROUND_BLUE;
    const WORD ATTR_DIM     = FOREGROUND_INTENSITY;                                       // dark gray
    const WORD ATTR_HEADER  = FOREGROUND_GREEN | FOREGROUND_BLUE  | FOREGROUND_INTENSITY; // cyan
    const WORD ATTR_PASS    = FOREGROUND_GREEN | FOREGROUND_INTENSITY;
    const WORD ATTR_FAIL    = FOREGROUND_RED   | FOREGROUND_INTENSITY;
    const WORD ATTR_UNKNOWN = FOREGROUND_RED   | FOREGROUND_GREEN | FOREGROUND_INTENSITY;  // yellow
    const WORD ATTR_TITLE   = FOREGROUND_RED   | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;
    // selected row: white text on a blue background
    const WORD ATTR_SELECT  = BACKGROUND_BLUE  | BACKGROUND_INTENSITY
                            | FOREGROUND_RED   | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY;

    struct Status { std::string text; WORD attr; };
    Status statusOf(const TestCase& t)
    {
        if (!t.isRan)   return { "UNKNOWN", ATTR_UNKNOWN };
        if (t.isPassed) return { "PASS",    ATTR_PASS };
        return                 { "FAIL",    ATTR_FAIL };
    }

    // one rendered row in the list area
    struct Row
    {
        std::string text;
        WORD        attr;
        int         sel;   // index into the selectable list, or -1 for headers/blanks
    };

    // write a full line in buffer coordinates, padded/truncated to width so it
    // also clears whatever was there before (flicker-free, no cursor moves)
    void putLine(HANDLE hOut, SHORT x, SHORT y, int width, WORD attr, const std::string& text)
    {
        if (width <= 0) return;
        std::string s = text;
        if (static_cast<int>(s.size()) > width) s.resize(static_cast<size_t>(width));
        s.resize(width, ' ');

        COORD c{ x, y };
        DWORD written = 0;
        WriteConsoleOutputCharacterA(hOut, s.c_str(), (DWORD)s.size(), c, &written);

        std::vector<WORD> attrs(width, attr);
        WriteConsoleOutputAttribute(hOut, attrs.data(), (DWORD)attrs.size(), c, &written);
    }

    std::vector<std::string> wrap(const std::string& s, int w)
    {
        std::vector<std::string> out;
        if (w <= 0) { out.push_back(s); return out; }
        std::istringstream iss(s);
        std::string word, line;
        while (iss >> word)
        {
            if (line.empty())                               line = word;
            else if ((int)(line.size() + 1 + word.size()) <= w) line += " " + word;
            else { out.push_back(line); line = word; }
        }
        if (!line.empty()) out.push_back(line);
        if (out.empty())   out.push_back("");
        return out;
    }
}

bool Interactive::Available()
{
    DWORD m = 0;
    return GetConsoleMode(GetStdHandle(STD_INPUT_HANDLE), &m) != 0
        && GetConsoleMode(GetStdHandle(STD_OUTPUT_HANDLE), &m) != 0;
}

void Interactive::Browse(const std::vector<Suite*>& suites)
{
    HANDLE hIn  = GetStdHandle(STD_INPUT_HANDLE);
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);

    // build the static render model + the selectable index -> (suite, case) map
    std::vector<Row>                   rows;
    std::vector<std::pair<int, int>>   sel;        // selectable -> (suiteIdx, caseIdx)
    std::vector<int>                   selRow;     // selectable -> index into rows

    for (int si = 0; si < (int)suites.size(); ++si)
    {
        Suite* s = suites[si];
        const auto& cases = s->getCases();

        int passed = 0, total = (int)cases.size();
        for (auto& c : cases) if (c.isRan && c.isPassed) ++passed;

        std::ostringstream hdr;
        hdr << s->getName() << "   (" << passed << "/" << total << " passed)";
        rows.push_back({ hdr.str(), ATTR_HEADER, -1 });

        for (int ci = 0; ci < total; ++ci)
        {
            Status st = statusOf(cases[ci]);
            std::string name = cases[ci].name;
            if (name.size() < 30) name.resize(30, ' ');
            std::string text = "   [" + st.text + "] " + name + "  " + cases[ci].message;

            int s_idx = (int)sel.size();
            sel.push_back({ si, ci });
            selRow.push_back((int)rows.size());
            rows.push_back({ text, st.attr, s_idx });
        }
        rows.push_back({ "", ATTR_DEFAULT, -1 });   // spacer
    }

    if (sel.empty()) return;

    // ---- enter raw console mode -------------------------------------------
    DWORD oldInMode = 0;
    GetConsoleMode(hIn, &oldInMode);
    DWORD newInMode = (oldInMode | ENABLE_EXTENDED_FLAGS | ENABLE_MOUSE_INPUT | ENABLE_WINDOW_INPUT)
                      & ~(ENABLE_QUICK_EDIT_MODE | ENABLE_LINE_INPUT | ENABLE_ECHO_INPUT);
    SetConsoleMode(hIn, newInMode);

    CONSOLE_CURSOR_INFO oldCursor{};
    GetConsoleCursorInfo(hOut, &oldCursor);
    CONSOLE_CURSOR_INFO hidden = oldCursor; hidden.bVisible = FALSE;
    SetConsoleCursorInfo(hOut, &hidden);

    int cur = 0;      // selected selectable index
    int top = 0;      // first rows[] index shown in the list viewport
    bool running = true;

    while (running)
    {
        CONSOLE_SCREEN_BUFFER_INFO csbi{};
        GetConsoleScreenBufferInfo(hOut, &csbi);
        const SHORT ox = csbi.srWindow.Left;
        const SHORT oy = csbi.srWindow.Top;
        const int   W  = csbi.srWindow.Right  - csbi.srWindow.Left + 1;
        const int   H  = csbi.srWindow.Bottom - csbi.srWindow.Top  + 1;

        const int listStart   = 3;
        const int detailLines  = 12;                      // separator + name + steps/expected
        const int detailStart  = (H - detailLines > listStart + 1) ? H - detailLines : listStart + 1;
        const int listH        = detailStart - listStart;

        // keep the selected case visible in the viewport
        int wantRow = selRow[cur];
        if (wantRow < top)            top = wantRow;
        if (wantRow >= top + listH)   top = wantRow - listH + 1;
        if (top < 0) top = 0;
        if (top > (int)rows.size() - 1) top = (int)rows.size() - 1;

        // header
        putLine(hOut, ox, oy + 0, W, ATTR_TITLE,
            " Interactive Test Report");
        putLine(hOut, ox, oy + 1, W, ATTR_DIM,
            " Up/Down move   Click/Enter select   PgUp/PgDn   Home/End   q quit");
        putLine(hOut, ox, oy + 2, W, ATTR_DIM, std::string(W, '-'));

        // list viewport
        for (int r = 0; r < listH; ++r)
        {
            int idx = top + r;
            SHORT y = (SHORT)(oy + listStart + r);
            if (idx < (int)rows.size())
            {
                const Row& row = rows[idx];
                bool selected = (row.sel == cur);
                WORD attr = selected ? ATTR_SELECT : row.attr;
                std::string text = row.text;
                if (selected) text = " >" + text.substr(text.size() >= 2 ? 2 : 0);
                putLine(hOut, ox, y, W, attr, text);
            }
            else
            {
                putLine(hOut, ox, y, W, ATTR_DEFAULT, "");
            }
        }

        // detail pane
        putLine(hOut, ox, (SHORT)(oy + detailStart), W, ATTR_DIM, std::string(W, '-'));
        {
            const TestCase& t = suites[sel[cur].first]->getCases()[sel[cur].second];
            Status st = statusOf(t);

            putLine(hOut, ox, (SHORT)(oy + detailStart + 1), W, st.attr,
                " " + t.name + "   [" + st.text + "]   (" + suites[sel[cur].first]->getName() + ")");

            int line = detailStart + 2;
            const int maxLine = H - 1;
            const int wrapW   = W - 12;

            auto emitWrapped = [&](const std::string& prefix, const std::string& value)
            {
                auto wrapped = wrap(value, wrapW);
                for (size_t i = 0; i < wrapped.size() && line <= maxLine; ++i, ++line)
                {
                    std::string lead = (i == 0) ? prefix : std::string(prefix.size(), ' ');
                    putLine(hOut, ox, (SHORT)(oy + line), W, ATTR_DEFAULT, " " + lead + wrapped[i]);
                }
            };

            // Steps: one numbered step per line
            if (line <= maxLine)
                putLine(hOut, ox, (SHORT)(oy + line++), W, ATTR_DIM, " Steps:");
            if (t.steps.empty())
            {
                if (line <= maxLine)
                    putLine(hOut, ox, (SHORT)(oy + line++), W, ATTR_DEFAULT, "   (not documented)");
            }
            else
            {
                for (auto& step : SplitSteps(t.steps))
                {
                    if (line > maxLine) break;
                    emitWrapped("  ", step);
                }
            }

            // Expected: single line (wrapped)
            emitWrapped("Expected: ", t.expected.empty() ? "(not documented)" : t.expected);

            while (line <= maxLine) putLine(hOut, ox, (SHORT)(oy + line++), W, ATTR_DEFAULT, "");
        }

        // ---- input --------------------------------------------------------
        INPUT_RECORD rec;
        DWORD read = 0;
        if (!ReadConsoleInput(hIn, &rec, 1, &read) || read == 0) continue;

        if (rec.EventType == KEY_EVENT && rec.Event.KeyEvent.bKeyDown)
        {
            WORD vk = rec.Event.KeyEvent.wVirtualKeyCode;
            char ch = rec.Event.KeyEvent.uChar.AsciiChar;
            if (vk == VK_ESCAPE || ch == 'q' || ch == 'Q') running = false;
            else if (vk == VK_UP   || ch == 'k') { if (cur > 0) --cur; }
            else if (vk == VK_DOWN || ch == 'j') { if (cur < (int)sel.size() - 1) ++cur; }
            else if (vk == VK_HOME) cur = 0;
            else if (vk == VK_END)  cur = (int)sel.size() - 1;
            else if (vk == VK_PRIOR) { cur -= listH; if (cur < 0) cur = 0; }                       // PgUp
            else if (vk == VK_NEXT)  { cur += listH; if (cur > (int)sel.size() - 1) cur = (int)sel.size() - 1; } // PgDn
        }
        else if (rec.EventType == MOUSE_EVENT)
        {
            const MOUSE_EVENT_RECORD& m = rec.Event.MouseEvent;
            bool click = (m.dwEventFlags == 0 || m.dwEventFlags == DOUBLE_CLICK)
                       && (m.dwButtonState & FROM_LEFT_1ST_BUTTON_PRESSED);
            if (m.dwEventFlags == MOUSE_WHEELED)
            {
                bool up = ((SHORT)HIWORD(m.dwButtonState)) > 0;
                if (up) { if (cur > 0) --cur; }
                else    { if (cur < (int)sel.size() - 1) ++cur; }
            }
            else if (click)
            {
                int screenRow = m.dwMousePosition.Y - oy;           // window-relative row
                int listRow   = screenRow - listStart;
                if (listRow >= 0 && listRow < listH)
                {
                    int idx = top + listRow;
                    if (idx >= 0 && idx < (int)rows.size() && rows[idx].sel >= 0)
                        cur = rows[idx].sel;
                }
            }
        }
        // WINDOW_BUFFER_SIZE_EVENT: next loop re-reads csbi and redraws
    }

    // ---- restore ----------------------------------------------------------
    SetConsoleCursorInfo(hOut, &oldCursor);
    SetConsoleMode(hIn, oldInMode);

    CONSOLE_SCREEN_BUFFER_INFO csbi{};
    GetConsoleScreenBufferInfo(hOut, &csbi);
    SetConsoleCursorPosition(hOut, { csbi.srWindow.Left, csbi.srWindow.Bottom });
    SetConsoleTextAttribute(hOut, ATTR_DEFAULT);
}
