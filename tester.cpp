#include <bits/stdc++.h>

using namespace std;

int test_main();
istringstream fin;
ostringstream fout;
extern string test_file_name;

bool RESULT_ONLY = false;
// 0: don't show diff
// 1: show only diff
// 2: show all lines
int SHOW_DIFF = 0;
const int DIFF_WIDTH = 20;

void trim(string& str)
{
    string whitespaces = " \t\n\r\f\v";
    str.erase(str.find_last_not_of(whitespaces) + 1);
    str.erase(0, str.find_first_not_of(whitespaces));
}

string read_block(istream& test_in) {
    string block, line;
    while (test_in.peek() != '=' && getline(test_in, line)) {
        trim(line);
        if (line.length() != 0) {
            if (block.length() != 0) block += '\n';
            block += line;
        }
    }
    return block;
}

vector<pair<string, string>> read_inputs() {
    const string input_path = test_file_name + ".in";
    ifstream test_in(input_path);
    if (!test_in) throw runtime_error("cannot open " + input_path);

    read_block(test_in);
    vector<pair<string, string>> tests;
    string separator;
    while (getline(test_in, separator)) {
        auto in = read_block(test_in);
        if (!getline(test_in, separator)) {
            throw runtime_error(input_path + ": missing '=' before expected output for test " +
                                to_string(tests.size() + 1));
        }
        tests.emplace_back(move(in), read_block(test_in));
    }

    if (test_in.bad()) throw runtime_error("cannot read " + input_path);
    if (tests.empty()) throw runtime_error(input_path + ": no tests found");
    return tests;
}

void line_diff(ostream& cout, const string& test_out, const string& test_result) {
    istringstream expected_stream(test_out);
    istringstream result_stream(test_result);

    string expected_line, result_line;
    int line_num = 1;
    
    cout << setw(8) << "Line #" << setw(DIFF_WIDTH) << "Expected" << setw(DIFF_WIDTH) << "Received" << endl;
    cout << string(DIFF_WIDTH * 2 + 8, '-') << endl;

    while (getline(expected_stream, expected_line) && getline(result_stream, result_line)) {
        if (SHOW_DIFF == 2 || expected_line != result_line) {
            cout << setw(8) << line_num
                 << (expected_line != result_line ? '*' : ' ')
                 << setw(DIFF_WIDTH - 1) << expected_line 
                 << setw(DIFF_WIDTH) << result_line << endl;
        }
        line_num++;
    }

    while (getline(expected_stream, expected_line)) {
        cout << setw(8) << line_num 
             << setw(DIFF_WIDTH) << expected_line 
             << setw(DIFF_WIDTH) << "(missing)" << endl;
        line_num++;
    }
    while (getline(result_stream, result_line)) {
        cout << setw(8) << line_num 
             << setw(DIFF_WIDTH) << "(missing)" 
             << setw(DIFF_WIDTH) << result_line << endl;
        line_num++;
    }
}

void print_result(ostream& cout, string& test_in, string& test_out, string& test_result, size_t& test_idx, double diff)
{
    if (RESULT_ONLY) {
        cout << test_result << endl;
    } else {
        if(test_result == test_out)
        { cout << fixed << setprecision(6) <<
            "test " << test_idx + 1 << " passed; " << diff << "ms" << endl; }
        else if(SHOW_DIFF != 0)
        { cout << fixed << setprecision(6) << 
            "TEST " << test_idx + 1 << " FAILED; " << diff << "ms" << endl;
            line_diff(cout, test_out, test_result); }
        else
        { cout << fixed << setprecision(6) <<
            "TEST " << test_idx + 1 << " FAILED; " << diff << "ms" << endl <<
            "input:\n" << test_in << endl <<
            "expected:\n" << test_out << endl <<
            "received:\n" << test_result << endl; }
    }
}

bool run_test(ofstream& test_results, string& test_in, string& test_out, size_t test_idx) {
    fin.clear();
    fout.clear();
    fin.str(test_in);
    fout.str("");
    auto start = chrono::steady_clock::now();
    test_main();
    auto end = chrono::steady_clock::now();
    double diff = chrono::duration<double, milli>(end - start).count();

    auto test_result = fout.str();

    fin.clear();
    fin.str(test_result);
    test_result = read_block(fin);
    
    print_result(cout, test_in, test_out, test_result, test_idx, diff);
    print_result(test_results, test_in, test_out, test_result, test_idx, diff);
    return test_result == test_out;
}

int main() {
    try {
        auto tests = read_inputs();
        const string output_path = test_file_name + ".out";
        ofstream test_results(output_path);
        if (!test_results) throw runtime_error("cannot open " + output_path);

        bool passed = true;
        for (size_t test_idx = 0; test_idx < tests.size(); test_idx++) {
            if (!run_test(test_results, tests[test_idx].first, tests[test_idx].second, test_idx)) passed = false;
        }

        test_results.close();
        if (!test_results) throw runtime_error("cannot write " + output_path);
        return (passed ? EXIT_SUCCESS : EXIT_FAILURE);
    } catch (const exception& error) {
        cerr << "tester: " << error.what() << '\n';
        return EXIT_FAILURE;
    }
}
