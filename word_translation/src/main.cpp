#include <algorithm>
#include <cctype>
#include <fstream>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <set>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

std::string lowercase(std::string word) {
    for (char& ch : word)
        ch = static_cast<char>(std::tolower(static_cast<unsigned char>(ch)));
    return word;
}

std::size_t editDistance(const std::string& a, const std::string& b) {
    std::vector<std::size_t> row(b.size() + 1);
    std::iota(row.begin(), row.end(), std::size_t{0});

    for (std::size_t i = 1; i <= a.size(); ++i) {
        std::size_t diagonal = row[0];
        row[0] = i;
        for (std::size_t j = 1; j <= b.size(); ++j) {
            const std::size_t above = row[j];
            row[j] = std::min({
                above + 1,
                row[j - 1] + 1,
                diagonal + (a[i - 1] != b[j - 1])
            });
            diagonal = above;
        }
    }
    return row.back();
}

enum class Mode { Skip, Extend, Correct };

Mode parseMode(const std::string& arg) {
    if (arg == "n" || arg == "nothing") return Mode::Skip;
    if (arg == "a" || arg == "add") return Mode::Extend;
    if (arg == "f" || arg == "find") return Mode::Correct;
    throw std::runtime_error("Invalid mode: " + arg);
}

class Vocabulary {
    std::map<std::string, std::string> entries;

    std::string correction(const std::string& word) const {
        std::size_t bestDistance = std::numeric_limits<std::size_t>::max();
        std::set<std::string> nearest;

        for (const auto& entry : entries) {
            const std::size_t distance = editDistance(word, entry.first);
            if (distance < bestDistance) {
                bestDistance = distance;
                nearest.clear();
            }
            if (distance == bestDistance) nearest.insert(entry.first);
        }

        if (nearest.empty()) return "";
        return entries.at(*nearest.begin()) + "_FND";
    }

public:
    explicit Vocabulary(const std::string& path) {
        std::ifstream input(path);
        if (!input) throw std::runtime_error("Cannot open dictionary: " + path);

        std::string line, key, value;
        while (std::getline(input, line)) {
            std::istringstream parser(line);
            if (!(parser >> key)) continue;
            if (!std::getline(parser >> std::ws, value) || value.empty())
                throw std::runtime_error("Missing value for: " + key);
            entries[lowercase(key)] = value;
        }
    }

    std::string translate(std::string word, Mode mode) {
        word = lowercase(word);
        const auto existing = entries.find(word);
        if (existing != entries.end()) return existing->second;

        if (mode == Mode::Extend)
            return entries.emplace(word, word + "_DYN").first->second;
        if (mode == Mode::Correct) return correction(word);
        return "";
    }

    void print(std::ostream& out) const {
        for (const auto& entry : entries)
            out << entry.first << ' ' << entry.second << '\n';
    }
};

int main(int argc, char* argv[]) {
    if (argc != 3 && argc != 4) {
        std::cerr << "Usage: " << argv[0] << " TEXT DICT [n|a|f]\n";
        return 1;
    }

    try {
        const Mode mode = argc == 4 ? parseMode(argv[3]) : Mode::Skip;
        std::ifstream source(argv[1]);
        if (!source)
            throw std::runtime_error("Cannot open text: " + std::string(argv[1]));
        Vocabulary vocabulary(argv[2]);

        std::cout << "NEW TEXT:\n";
        std::string line;
        while (std::getline(source, line)) {
            std::istringstream words(line);
            std::string token;
            bool first = true;
            while (words >> token) {
                const std::string result = vocabulary.translate(token, mode);
                if (result.empty()) continue;
                if (!first) std::cout << ' ';
                std::cout << result;
                first = false;
            }
            std::cout << '\n';
        }

        std::cout << "\nNEW DICT:\n";
        vocabulary.print(std::cout);
    }
    catch (const std::exception& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
}
