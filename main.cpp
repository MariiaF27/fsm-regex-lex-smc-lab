// main.cpp
#include <iostream>
#include <memory>
#include "regex.h"
#include "lexrecognizer.h"
#include "smcrecognizer.h"
#include <chrono>

std::unique_ptr<IRecognizer> create_recognizer(const std::string& type) {
    if (type == "regex")  return std::make_unique<Regex::RegexRecognizer>();
    if (type == "lex")    return std::make_unique<LexRecognizer>();
    if (type == "smc")    return std::make_unique<SMC::SMCRecognizer>();
    throw std::invalid_argument("Unknown recognizer type: " + type);
}
/*
std::string generate_test_string(size_t target_len) {
    if (target_len < 15) return "\\\\S\\R";

    std::string res = "\\\\SERVER\\RES\\";
    std::string folder = "dir\\";

    while (res.length() + folder.length() <= target_len) {
        res += folder;
    }

    size_t remaining = target_len - res.length();
    if (remaining > 0) {
        res += std::string(remaining, 'a');
    }

    return res;
}*/

std::string generate_test_string(size_t target_len) {
    const std::string prefix = "\\\\SERVER\\RES\\";
    const std::string component = "dir\\";
    size_t comp_len = component.length();

    if (target_len <= prefix.length()) {
        return prefix.substr(0, target_len);
    }

    std::string result = prefix;
    size_t remaining = target_len - result.length();

    while (remaining >= comp_len) {
        result += component;
        remaining -= comp_len;
    }

    if (remaining > 0) {
        result += std::string(remaining, 'a');
    }

    return result;
}

void run_benchmarks(const std::string& type) {
    std::vector<size_t> length;
    length = {1000, 5000, 10000, 20000, 30000, 40000, 50000, 60000, 70000, 80000, 90000, 100000};
    const int iterations = 100;

    std::cout << "Таймирование для режима: " << type << "\n";
    std::cout << std::setw(10) << "Длина" << std::setw(20) << "Среднее время (мкс)" << "\n";
    std::cout << "----------------------------------------------\n";

    for (size_t len : length) {
        std::string test_str = generate_test_string(len);

        auto recognizer = create_recognizer(type);
        auto start = std::chrono::high_resolution_clock::now();
        for (int i=0; i<iterations; ++i) {
            recognizer->processString(test_str);
        }
        auto end = std::chrono::high_resolution_clock::now();
        auto duration = std::chrono::duration_cast<std::chrono::nanoseconds>(end - start).count();
        double avg_micros = static_cast<double>(duration)/(iterations*1000.0);
        std::cout << std::setw(10) << len << std::setw(20) << std::fixed << std::setprecision(3) << avg_micros << "\n";
    }
}


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " {regex|lex|smc}\n";
        return 1;
    }

    std::string mode = argv[1];

    bool is_bench = (argc == 3 && std::string(argv[2]) == "bench");

    if (is_bench) {
        try {
            run_benchmarks(mode);
        } catch (const std::exception& e) {
            std::cerr << "ошибка в режиме бенчмарка: " << e.what() << "\n";
            return 1;
        }
        return 0;
    }

    std::unique_ptr<IRecognizer> recognizer;
    try {
        recognizer = create_recognizer(mode);
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << "\n";
        return 1;
    }

    std::cout << "Режим: " << mode << "\n"
              << "Вводите строки (пустая строка = выход):\n";

    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.empty()) break;

        bool valid = recognizer->processString(line);

        std::cout << (valid ? "OK   " : "ERR  ") << line << "\n";
    }

    std::cout << "\nСтатистика серверов:\n";
    auto stats = recognizer->getStatistics();
    if (stats.empty()) {
        std::cout << "(нет корректных строк)\n";
    } else {
        for (const auto& [server, count] : stats) {
            std::cout << server << " → " << count << "\n";
        }
    }

    return 0;
}