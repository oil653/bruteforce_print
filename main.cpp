#include <iostream>
#include <unistd.h>

bool to_int(const std::string& str, int &converted) { // converts a string reference to an int and returns the success state
    try {
        converted = std::stoi(str);
    } catch (std::invalid_argument &e) {
        std::cerr << str << " is probably not a valid number!" << std::endl;
        return false;
    } catch (std::out_of_range &e) {
        std::cerr << str << " is out of range!" << std::endl;
        return false;
    }
    return true;
}

void print_help() {
    std::cout << "-t ns             to set the pause between character switch in nanoseconds. Default is 8000." << std::endl;
    std::cout << "-n                if called it will print a new line after letters and numbers." << std::endl;
    std::cout << "-h                you're reading it right now" << std::endl << std::endl;
    std::cout << "Note: on some terminals too fast character switching may look bad." << std::endl;
}

int main(const int agrc, char **argv) {
    std::string print;
    int sleepTime {8000}; // in ns
    bool newLines {false};

    if (agrc > 0) {
        for (int i = 1; i < agrc; i++) {
            if (std::string(argv[i]) == "-t") {
                if (i + 1 >= agrc) {
                    std::cerr << "Expected argument after -t, got nothing.";
                    return -1;
                } // Checks if we have a next argument

                if (!(to_int(std::string(argv[i+1]),sleepTime))) return -1;

                i++; // Increment it with one so it won't be added to print string
                continue;
            }
            if (std::string(argv[i]) == "-h") {
                print_help();
                return 0;
            }
            if (std::string(argv[i]) == "-n") {
                newLines = true;
                continue;
            }
            print.append(argv[i]);
            if (i != agrc - 1) print.append(" ");
        }
    }
    if (print.empty()) print = "Hello, World!";

    for (int x = 0; x < print.length(); x++) {
        constexpr int lastPrintable {126};
        const char currentChar {print.at(x)};
        int i {31}; // 31 is the first printable ascii character after space
        while (i < lastPrintable) {
            const char ch = i;

            std::string_view currentString {print};
            currentString.remove_suffix(print.length() - x);

            std::cout << "\r" << currentString << ch << std::flush;

            if (ch == currentChar) {
                i = 256;
                if (ch > 47) {
                    // 47 is "0", after space and some symbols, we don't want to make a new line after symbols.
                    if (newLines) std::cout << std::endl;
                }
                break;
            }
            usleep(sleepTime);
            std::cout << "\b";
            i++;
        }
    }
}
