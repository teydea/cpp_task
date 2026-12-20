#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

class ParserException : public runtime_error
{
public:
    explicit ParserException(const string& message)
        : runtime_error(message) {}
};

class FileOpenException : public ParserException
{
public:
    explicit FileOpenException(const string& filename)
        : ParserException("Cannot open file: " + filename) {}
};

class HeaderReadException : public ParserException
{
public:
    HeaderReadException()
        : ParserException("Cannot read header") {}
};

class EmptyColumnNameException : public ParserException
{
public:
    explicit EmptyColumnNameException(size_t column)
        : ParserException("Empty column name: " + to_string(column)) {}
};

class IncorrectColumnCountException : public ParserException
{
public:
    IncorrectColumnCountException(int line, size_t expected, size_t actual)
        : ParserException("Line " + to_string(line) +
            ": incorrect number of columns (expected " + to_string(expected) +
            ", got " + to_string(actual) + ")") {}
};

class InvalidNumberException : public ParserException
{
public:
    InvalidNumberException(int line, size_t column, const string& value)
        : ParserException("Line " + to_string(line) +
            ", column " + to_string(column) +
            ": invalid number '" + value + "'") {}
};

class FileReadException : public ParserException
{
public:
    FileReadException()
        : ParserException("File reading error") {}
};

vector<string> split(const string& line, char delimiter)
{
    vector<string> result;
    istringstream stream(line);
    string value;

    while (getline(stream, value, delimiter))
    {
        result.push_back(value);
    }

    if (line.empty() || line.back() == delimiter)
    {
        result.push_back("");
    }

    return result;
}

void parseFile(const string& filename,
    vector<string>& headers,
    vector<vector<double>>& data)
{
    ifstream file(filename);

    if (!file.is_open())
    {
        throw FileOpenException(filename);
    }

    string line;

    if (!getline(file, line))
    {
        throw HeaderReadException();
    }

    if (!line.empty() && line.back() == '\r')
        line.pop_back();

    char delimiter = '\t';

    if (line.find('\t') == string::npos &&
        line.find(',') != string::npos)
    {
        delimiter = ',';
    }

    headers = split(line, delimiter);

    for (size_t i = 0; i < headers.size(); i++)
    {
        if (headers[i].find_first_not_of(" \t") == string::npos)
        {
            throw EmptyColumnNameException(i + 1);
        }
    }

    int lineNumber = 1;
    
    while (getline(file, line))
    {
        lineNumber++;

        if (!line.empty() && line.back() == '\r')
            line.pop_back();

        vector<string> values = split(line, delimiter);
        vector<double> row;

        if (values.size() != headers.size())
        {
            throw IncorrectColumnCountException(
                lineNumber, headers.size(), values.size());
        }

        for (size_t i = 0; i < values.size(); i++)
        {
            istringstream stream(values[i]);
            double number;

            if (!(stream >> number))
            {
                throw InvalidNumberException(lineNumber, i + 1, values[i]);
            }

            stream >> ws;

            if (!stream.eof())
            {
                throw InvalidNumberException(lineNumber, i + 1, values[i]);
            }

            row.push_back(number);
        }

        data.push_back(row);
    }

    if (file.bad() || !file.eof())
    {
        throw FileReadException();
    }

    file.close();
}

void printTable(const vector<string>& headers, const vector<vector<double>>& data)
{
    const auto printRow = [](const auto& row) {
        for (size_t i = 0; i < row.size(); ++i)
        {
            if (i != 0)
                cout << '\t';
            cout << row[i];
        }
        cout << '\n';
    };

    printRow(headers);
    for (const auto& row : data)
        printRow(row);
}

int main(int argc, char* argv[])
{
    if (argc != 2)
    {
        cerr << "Usage: " << argv[0] << " <INPUT_FILE>\n";
        return 1;
    }

    try
    {
        vector<string> headers;
        vector<vector<double>> data;
        parseFile(argv[1], headers, data);
        printTable(headers, data);
    }
    catch (const ParserException& e)
    {
        cerr << "Error: " << e.what() << '\n';
        return 1;
    }
    catch (const exception& e)
    {
        cerr << "Unexpected error: " << e.what() << '\n';
        return 1;
    }

    return 0;
}
