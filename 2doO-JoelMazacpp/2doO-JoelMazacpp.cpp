// 2doO-JoelMazacpp.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <string_view>
#include <vector>
#include <cstdlib>

namespace {
    void print_usage(std::string_view prog) {
        std::cout << "Usage: " << prog << " [--name <name>] [--message <text>] [--repeat <n>]\n"
                  << "  --name    Set the name used in the default message (default: \"Joel Maza Delgado\")\n"
                  << "  --message Provide a custom message to print (overrides default message)\n"
                  << "  --repeat  Number of times to print the message (1-100, default: 1)\n"
                  << "  -h, --help  Show this help message\n";
    }

    int to_int_checked(std::string_view s, int fallback) {
        try {
            size_t pos = 0;
            int v = std::stoi(std::string(s), &pos);
            if (pos == 0) return fallback;
            return v;
        } catch (...) {
            return fallback;
        }
    }
}

int main(int argc, char* argv[])
{
    // Default values
    std::string name = "Joel Maza Delgado";
    std::string message;
    int repeat = 1;

    // Simple argument parsing
    std::vector<std::string_view> args;
    args.reserve(argc);
    for (int i = 0; i < argc; ++i) args.emplace_back(argv[i]);

    for (int i = 1; i < argc; ++i) {
        std::string_view a = args[i];
        if (a == "-h" || a == "--help") {
            print_usage(args[0]);
            return 0;
        } else if (a == "--name" && i + 1 < argc) {
            name = std::string(args[++i]);
        } else if (a == "--message" && i + 1 < argc) {
            message = std::string(args[++i]);
        } else if (a == "--repeat" && i + 1 < argc) {
            repeat = to_int_checked(args[++i], repeat);
            if (repeat < 1) repeat = 1;
            if (repeat > 100) repeat = 100;
        } else {
            // If unknown arg, treat the rest as a custom message
            // join remaining args into message
            std::string custom;
            for (int j = i; j < argc; ++j) {
                if (j > i) custom += ' ';
                custom += args[j];
            }
            message = std::move(custom);
            break;
        }
    }

    if (message.empty()) {
        message = "Hello World! 2do O LIDTS " + name;
    }

    for (int i = 0; i < repeat; ++i) {
        std::cout << message;
        if (i + 1 < repeat) std::cout << '\n';
    }
    std::cout << '\n';
    return 0;
}