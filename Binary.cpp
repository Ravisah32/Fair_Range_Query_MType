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

// Insert into BST (duplicates go to the right)
Node *insert(Node *root, double value, int index)
{
    if (!root)
        return new Node(value, index);
    if (value < root->value)
        root->left = insert(root->left, value, index);
    else
        root->right = insert(root->right, value, index);
    return root;
}

// Robust inclusive range query:
// If node->value < low => all left subtree < low => go right
// If node->value > high => all right subtree > high => go left
// Else node->value in [low,high] => search left, report node, search right
void rangeQuery(Node *root, double low, double high, vector<int> &result)
{
    if (!root)
        return;
    if (root->value < low)
    {
        rangeQuery(root->right, low, high, result);
    }
    else if (root->value > high)
    {
        rangeQuery(root->left, low, high, result);
    }
    else
    {
        // root in range
        rangeQuery(root->left, low, high, result);
        result.push_back(root->index);
        rangeQuery(root->right, low, high, result);
    }
}

// trim helper for CSV fields
static inline string trim(const string &s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int main()
{
    // Open CSV (expects file in working dir named balls.csv)
    ifstream file("balls.csv");
    if (!file.is_open())
    {
        cerr << "Error: Could not open file balls.csv\n";
        return 1;
    }

    string line;
    if (!getline(file, line))
    {
        cerr << "Error: CSV empty or missing header\n";
        return 1;
    } // skip header

    Node *root = nullptr;
    unordered_map<int, double> indexToValue;

    // Read CSV rows
    while (getline(file, line))
    {
        if (line.size() == 0)
            continue;
        stringstream ss(line);
        string col1, col2, col3;
        getline(ss, col1, ',');
        getline(ss, col2, ',');
        getline(ss, col3, ','); // take third column

        col1 = trim(col1);
        col3 = trim(col3);
        if (col1.empty() || col3.empty())
            continue;

        int index = stoi(col1);
        double value;
        try
        {
            value = stod(col3);
        }
        catch (...)
        {
            // skip malformed numeric
            continue;
        }

        root = insert(root, value, index);
        indexToValue[index] = value;
    }
    file.close();

    cout << "Built BST from balls.csv (3rd column keys). \n";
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
        double low = v - x;  // left = v - x
        double high = v + x; // right = v + x
        if (low > high)
            swap(low, high); // robustness if x negative

        vector<int> result;
        rangeQuery(root, low, high, result);

        cout << "Indices with values in range [" << low << ", " << high << "]: ";
        if (result.empty())
        {
            cout << "None\n";
        }
        else
        {
            // Print indices (sorted by BST in-order order; if you want sorted by index, sort result)
            for (int idx : result)
                cout << idx << " ";
            cout << "\n";
        }
    }
    return 0;
}
