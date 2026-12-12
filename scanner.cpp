#include <cstddef>
#include <functional>
#include <initializer_list>
#include <ncurses.h>
#include <cstdio>
#include <shared_mutex>
#include <string>
#include <array>

std::string run_command(const std::string& command) {
    std::array<char, 128> buffer;
    std::string result = "";

    FILE* pipe = popen(command.c_str(), "r");
    if (!pipe) return "";

    while (fgets(buffer.data(), buffer.size(), pipe) != nullptr)
    {
        result += buffer.data();
    }

    pclose(pipe);
    return result;
}

std::string get_ping_time(const std::string& ip) {
    std::string cmd = "ping -c 1 -W 1 " + ip + " 2>/dev/null";
    std::string output = run_command(cmd);

    size_t time_pos = output.find("time=");
    if (time_pos == std::string::npos) {
        return "offline";
    }

    size_t ms_pos = output.find(" ms", time_pos);
    if (ms_pos == std::string::npos) {
        return "Offline";
    }

    size_t start = time_pos + 5;
    size_t length = ms_pos - start;
    return output.substr(start, length) + " ms";
}

int main() {
    initscr();
    noecho();
    curs_set(0);
    mvprintw(2, 4, "Pinging 1.1.1.1... please wait...");
    refresh();

    std::string ping_result = get_ping_time("1.1.1.1");
    clear();
    mvprintw(2, 4, "Target IP : 1.1.1.1");
    mvprintw(3, 4, "Ping Time : %s", ping_result.c_str());
    mvprintw(5, 4, "Press any key to exit.");
    refresh();
    getch();
    endwin();
    return 0;
}
