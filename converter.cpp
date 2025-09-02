#include <bits/stdc++.h>
using namespace std;

// trim whitespace
string trim(const string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int main()
{
    ifstream infile("input_colors.csv");
    if (!infile.is_open())
    {
        cerr << "Error: Could not open input_colors.csv\n";
        return 1;
    }

    ofstream outfile("output_colors.csv");
    if (!outfile.is_open())
    {
        cerr << "Error: Could not open output_colors.csv\n";
        return 1;
    }

    string line;
    // skip header
    getline(infile, line);

    // write output header
    outfile << "Index,Color,Red-Blue,Red-Green,Blue-Green\n";

    int rb_sum = 0, rg_sum = 0, bg_sum = 0;

    while (getline(infile, line))
    {
        if (line.empty())
            continue;
        stringstream ss(line);
        string col1, col2;
        getline(ss, col1, ',');
        getline(ss, col2, ',');

        int index = stoi(trim(col1));
        string color = trim(col2);

        // update cumulative sums according to rules
        if (color == "Red")
        {
            rb_sum += 1;
            rg_sum += 1;
            // no effect on Blue-Green
        }
        else if (color == "Blue")
        {
            rb_sum -= 1;
            bg_sum += 1;
            // no effect on Red-Green
        }
        else if (color == "Green")
        {
            rg_sum -= 1;
            bg_sum -= 1;
            // no effect on Red-Blue
        }

        outfile << index << "," << color << "," << rb_sum << "," << rg_sum << "," << bg_sum << "\n";
    }

    infile.close();
    outfile.close();

    cout << "Processing complete. See output_colors.csv\n";
    return 0;
}
