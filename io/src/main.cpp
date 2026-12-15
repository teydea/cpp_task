#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <stdexcept>

using namespace std;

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
        throw runtime_error("Cannot open file: " + filename);
    }

    string line;

    if (!getline(file, line))
    {
        throw runtime_error("Cannot read header");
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
            throw runtime_error(
                "Empty column name: " + to_string(i + 1));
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
            throw runtime_error(
                "Line " + to_string(lineNumber) +
                ": incorrect number of columns");
        }

        for (size_t i = 0; i < values.size(); i++)
        {
            istringstream stream(values[i]);
            double number;

            if (!(stream >> number))
            {
                throw runtime_error(
                    "Line " + to_string(lineNumber) +
                    ", column " + to_string(i + 1) +
                    ": invalid number '" + values[i] + "'");
            }

            stream >> ws;

            if (!stream.eof())
            {
                throw runtime_error(
                    "Line " + to_string(lineNumber) +
                    ", column " + to_string(i + 1) +
                    ": invalid number '" + values[i] + "'");
            }

            row.push_back(number);
        }

        data.push_back(row);
    }

    if (file.bad() || !file.eof())
    {
        throw runtime_error("File reading error");
    }

    file.close();
}

int main(int argc, char* argv[])
{
    vector<string> headers;
    vector<vector<double>> data;

    try
    {
        parseFile(argc > 1 ? argv[1] : "data/input.tsv", headers, data);

        for (size_t i = 0; i < headers.size(); i++)
            cout << headers[i] << '\t';

        cout << endl;

        for (size_t i = 0; i < data.size(); i++)
        {
            for (size_t j = 0; j < data[i].size(); j++)
                cout << data[i][j] << '\t';
            cout << endl;
        }
    }
    catch (const exception& e)
    {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
