#include <bits/stdc++.h>
using namespace std;

// --- 1D BST Node ---
struct Node
{
    double value; // key: from 3rd column
    int index;    // payload: from 1st column
    Node *left, *right;
    Node(double v, int i) : value(v), index(i), left(nullptr), right(nullptr) {}
};

// Insert into BST
Node *insert(Node *root, double value, int index)
{
    if (!root)
        return new Node(value, index);
    if (value < root->value)
        root->left = insert(root->left, value, index);
    else
        root->right = insert(root->right, value, index); // duplicates go right
    return root;
}

// Inclusive range query: collect indices with value in [low, high]
void rangeQuery(Node *root, double low, double high, vector<int> &result)
{
    if (!root)
        return;

    // If current node is in range, collect it
    if (low <= root->value && root->value <= high)
    {
        result.push_back(root->index);
    }
    // Explore left subtree if it can contain values >= low (inclusive to keep boundary/dupes)
    if (low <= root->value)
    {
        rangeQuery(root->left, low, high, result);
    }
    // Explore right subtree if it can contain values <= high (inclusive to keep boundary/dupes)
    if (high >= root->value)
    {
        rangeQuery(root->right, low, high, result);
    }
}

// Simple trim for CSV fields
static inline string trim(string s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int main()
{
    // Open CSV (same as your Binary.cpp behavior)
    ifstream file("balls.csv");
    if (!file.is_open())
    {
        cerr << "Error: Could not open file balls.csv" << endl;
        return 1;
    }

    string line;
    getline(file, line); // skip header (expects at least 3 columns)

    Node *root = nullptr;
    unordered_map<int, double> indexToValue; // for quick lookup of v by index

    // Read CSV rows
    while (getline(file, line))
    {
        stringstream ss(line);
        string col1, col2, col3;

        getline(ss, col1, ','); // 1st column (index)
        getline(ss, col2, ','); // 2nd column (color or whatever)
        getline(ss, col3, ','); // 3rd column (numeric value)

        col1 = trim(col1);
        col3 = trim(col3);
        if (col1.empty() || col3.empty())
            continue;

        int index = stoi(col1);
        double value = stod(col3);

        root = insert(root, value, index);
        indexToValue[index] = value;
    }
    file.close();

    // --- Query loop: now takes (index, x) and derives [low, high] from it ---
    cout << "Enter queries as: index x   (enter -1 -1 to stop)\n";
    while (true)
    {
        int queryIndex;
        double x;
        if (!(cin >> queryIndex >> x))
            break;

        if (queryIndex == -1 && x == -1)
            break;

        auto it = indexToValue.find(queryIndex);
        if (it == indexToValue.end())
        {
            cout << "Index not found in CSV.\n";
            continue;
        }

        double v = it->second;
        double low = -x + v; // per your formula
        double high = x + v; // per your formula
        if (low > high)
            swap(low, high); // safety if x is negative

        vector<int> result;
        rangeQuery(root, low, high, result);

        cout << "Indices with values in range [" << low << ", " << high << "]: ";
        if (result.empty())
        {
            cout << "None";
        }
        else
        {
            for (int idx : result)
                cout << idx << " ";
        }
        cout << "\n";
    }

    return 0;
}
