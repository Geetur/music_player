#include "music_player.h"

#include <iostream>
#include <string>

namespace {

bool read_line(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    return static_cast<bool>(std::getline(std::cin, out));
}

// Returns false only if input has ended (EOF).
bool read_title(std::string& title) {
    while (true) {
        if (!read_line("Song title: ", title)) return false;
        std::size_t first = title.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) {
            std::cout << "Title cannot be empty.\n";
            continue;
        }
        std::size_t last = title.find_last_not_of(" \t\r\n");
        title = title.substr(first, last - first + 1);
        return true;
    }
}

bool read_length(double& length) {
    std::string line;
    while (true) {
        if (!read_line("Song length in minutes (e.g. 3.5): ", line)) return false;
        try {
            std::size_t pos = 0;
            length = std::stod(line, &pos);
            if (length > 0 && line.find_first_not_of(" \t\r\n", pos) == std::string::npos)
                return true;
        } catch (...) {
        }
        std::cout << "Please enter a positive number.\n";
    }
}

void print_menu() {
    std::cout << "\n=========== MUSIC PLAYER ===========\n"
              << " 1. Like song       2. Unlike song\n"
              << " 3. Queue song      4. Unqueue song\n"
              << " 5. Play            6. Next\n"
              << " 7. Toggle repeat   8. Shuffle queue\n"
              << " 9. Show status     0. Quit\n"
              << "====================================\n";
}

}  // namespace

int main() {
    Player player;
    std::string line, title;
    double length = 0;

    while (true) {
        print_menu();
        if (!read_line("Choice: ", line)) break;           // EOF => quit
        char choice = (line.size() == 1) ? line[0] : '?';

        switch (choice) {
            case '1':
                if (!read_title(title) || !read_length(length)) return 0;
                player.like_song(title, length);
                break;
            case '2':
                if (!read_title(title)) return 0;
                player.unlike_song(title);
                break;
            case '3':
                if (!read_title(title) || !read_length(length)) return 0;
                player.queue_song(title, length);
                break;
            case '4':
                if (!read_title(title)) return 0;
                player.unqueue_song(title);
                break;
            case '5': player.play(); break;
            case '6': player.next(); break;
            case '7': player.toggle_repeat(); break;
            case '8': player.shuffle_queue(); break;
            case '9': player.show_status(); break;
            case '0':
                std::cout << "Goodbye!\n";
                return 0;
            default:
                std::cout << "Invalid choice. Enter a number from 0-9.\n";
        }
    }
    return 0;
}
