#include <algorithm>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <numeric>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class VocabularyException : public std::runtime_error {
public:
    explicit VocabularyException(const std::string& message)
        : std::runtime_error(message) {}
};

class InvalidModeException : public VocabularyException {
public:
    explicit InvalidModeException(const std::string& mode)
        : VocabularyException("Invalid mode: " + mode) {}
};

class FileOpenException : public VocabularyException {
public:
    FileOpenException(const std::string& type, const std::string& path)
        : VocabularyException("Cannot open " + type + ": " + path) {}
};

class FileReadException : public VocabularyException {
public:
    FileReadException(const std::string& type, const std::string& path)
        : VocabularyException("Cannot read " + type + ": " + path) {}
};

class DictionaryFormatException : public VocabularyException {
public:
    explicit DictionaryFormatException(std::size_t line)
        : VocabularyException("Dictionary line " + std::to_string(line) +
                              ": expected one word per line") {}
};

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
    throw InvalidModeException(arg);
}

class Vocabulary {
    std::set<std::string> entries;

    std::string correction(const std::string& word) const {
        std::size_t bestDistance = std::numeric_limits<std::size_t>::max();
        auto best = entries.end();

        // The set is sorted, so the first word wins a tie.
        for (auto it = entries.begin(); it != entries.end(); ++it) {
            const std::size_t distance = editDistance(word, *it);
            if (distance < bestDistance) {
                bestDistance = distance;
                best = it;
            }
        }

        if (best == entries.end()) return "";
        return *best + "_FND";
    }

public:
    explicit Vocabulary(const std::string& path) {
        std::ifstream input(path);
        if (!input) throw FileOpenException("dictionary", path);

        std::string line;
        std::size_t lineNumber = 0;
        while (std::getline(input, line)) {
            ++lineNumber;
            std::istringstream parser(line);
            std::string word, extra;
            if (!(parser >> word)) continue;
            if (parser >> extra)
                throw DictionaryFormatException(lineNumber);
            entries.insert(lowercase(word));
        }
        if (input.bad() || !input.eof())
            throw FileReadException("dictionary", path);
    }

    std::string processWord(std::string word, Mode mode) {
        word = lowercase(word);
        const auto existing = entries.find(word);
        if (existing != entries.end()) return *existing;

        switch (mode) {
        case Mode::Extend:
            entries.insert(word);
            return word + "_DYN";
        case Mode::Correct:
            return correction(word);
        case Mode::Skip:
            return "";
        }
        return "";
    }

    void print(std::ostream& out) const {
        for (const auto& word : entries)
            out << word << '\n';
    }
};

void processText(std::istream& source, std::ostream& out,
                   Vocabulary& vocabulary, Mode mode) {
    std::string line;
    while (std::getline(source, line)) {
        std::istringstream words(line);
        std::string token;
        bool first = true;
        while (words >> token) {
            const std::string result = vocabulary.processWord(token, mode);
            if (result.empty()) continue;
            if (!first) out << ' ';
            out << result;
            first = false;
        }
        out << '\n';
    }
}

int main(int argc, char* argv[]) {
    if (argc != 3 && argc != 4) {
        std::cerr << "Usage: " << argv[0] << " TEXT DICT [n|a|f]\n";
        return 1;
    }

    try {
        const Mode mode = argc == 4 ? parseMode(argv[3]) : Mode::Skip;
        std::ifstream source(argv[1]);
        if (!source)
            throw FileOpenException("text", argv[1]);
        Vocabulary vocabulary(argv[2]);

        std::cout << "NEW TEXT:\n";
        processText(source, std::cout, vocabulary, mode);
        if (source.bad() || !source.eof())
            throw FileReadException("text", argv[1]);

        std::cout << "\nNEW DICT:\n";
        vocabulary.print(std::cout);
    }
    catch (const VocabularyException& error) {
        std::cerr << "Error: " << error.what() << '\n';
        return 1;
    }
    catch (const std::exception& error) {
        std::cerr << "Unexpected error: " << error.what() << '\n';
        return 1;
    }
    return 0;
}
