#include <charconv>
#include <iostream>
#include <sstream>
#include <string>
#include <string_view>

[[nodiscard]] std::string trim(std::string text) {
    constexpr auto spaces = " \t\r\n";
    const auto first = text.find_first_not_of(spaces);
    if (first == std::string::npos) {
        return {};
    }
    const auto last = text.find_last_not_of(spaces);
    return text.substr(first, last - first + 1);
}

[[nodiscard]] constexpr bool has_comma(std::string_view line) {
    return line.find(',') != std::string_view::npos;
}

[[nodiscard]] std::string get_name(std::string_view line) {
    return trim(std::string(line.substr(0, line.find(','))));
}

[[nodiscard]] int get_age(std::string_view line) {
    const auto comma = line.find(',');
    if (comma == std::string_view::npos) {
        return -1;
    }
    const auto text = trim(std::string(line.substr(comma + 1)));
    int age = 0;
    const auto end = text.data() + text.size();
    const auto result = std::from_chars(text.data(), end, age);
    if (result.ec != std::errc{} || result.ptr != end || age < 0 || age > 150) {
        return -1;
    }
    return age;
}

[[nodiscard]] constexpr bool is_valid(std::string_view name, int age) {
    return !name.empty() && age >= 0 && age <= 150;
}

[[nodiscard]] constexpr bool is_adult(int age) {
    return age >= 18;
}

[[nodiscard]] constexpr std::string_view category(int age) {
    if (!is_adult(age)) {
        return "child";
    }
    return age < 65 ? "adult" : "senior";
}

void print_report(std::string_view name, int age, std::ostream& out = std::cout) {
    out << "name=" << name << '\n'
        << "age=" << age << '\n'
        << "adult=" << (is_adult(age) ? "yes" : "no") << '\n';
}

void process_user(std::string_view raw) {
    if (!has_comma(raw)) {
        std::cerr << "bad line: " << raw << "\n";
        return;
    }

    std::string name = get_name(raw);
    int age = get_age(raw);

    if (!is_valid(name, age)) {
        std::cerr << "invalid user: " << raw << "\n";
        return;
    }

    print_report(name, age);
}

int run_checks() {
    int failures = 0;
    auto check = [&](std::string_view name, bool passed) {
        if (passed) {
            std::cout << name << " OK\n";
        } else {
            std::cout << name << " FAIL\n";
            ++failures;
        }
    };

    check("trim", trim("  Ann Lee\t") == "Ann Lee" && trim("  ").empty() && trim("").empty());
    check("has_comma", has_comma("Bob,25") && !has_comma("Bob"));
    check("get_name", get_name(" Bob ,25") == "Bob" && get_name(",25").empty());
    check("get_age", get_age("Bob, 25 ") == 25 && get_age("Bob,0") == 0 &&
          get_age("Bob,150") == 150 && get_age("Bob,-1") == -1 && get_age("Bob,151") == -1 &&
          get_age("Bob,25x") == -1 && get_age("Bob,") == -1 && get_age("Bob") == -1);
    check("is_valid", is_valid("Bob", 0) && is_valid("Bob", 150) &&
          !is_valid("", 25) && !is_valid("Bob", -1) && !is_valid("Bob", 151));
    check("is_adult", !is_adult(17) && is_adult(18));
    check("category", category(17) == "child" && category(18) == "adult" &&
          category(64) == "adult" && category(65) == "senior");
    std::ostringstream report;
    print_report("Bob", 25, report);
    check("print_report", report.str() == "name=Bob\nage=25\nadult=yes\n");
    return failures == 0 ? 0 : 1;
}

int main(int argc, char* argv[]) {
    if (argc == 2 && std::string_view(argv[1]) == "--test") {
        return run_checks();
    }
    std::string line;
    if (std::getline(std::cin, line)) {
        process_user(line);
    }
}
