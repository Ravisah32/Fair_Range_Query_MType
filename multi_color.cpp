#include <bits/stdc++.h>
using namespace std;

// ----- Point -----
struct Point
{
    double coords[3]; // rb, rg, bg
    int index;
};

// ----- Range Tree Node -----
struct RangeTreeNode
{
    int dim; // splitting dimension (0=rb, 1=rg, 2=bg)
    double split;
    Point *pt;
    RangeTreeNode *left, *right;
    RangeTreeNode(int d, double s, Point *p)
        : dim(d), split(s), pt(p), left(nullptr), right(nullptr) {}
};

// Build range tree recursively
RangeTreeNode *buildTree(vector<Point *> &pts, int depth)
{
    if (pts.empty())
        return nullptr;
    int dim = depth % 3; // cycle through dimensions
    sort(pts.begin(), pts.end(), [&](Point *a, Point *b)
         { return a->coords[dim] < b->coords[dim]; });
    int mid = pts.size() / 2;
    RangeTreeNode *node = new RangeTreeNode(dim, pts[mid]->coords[dim], pts[mid]);
    vector<Point *> leftPts(pts.begin(), pts.begin() + mid);
    vector<Point *> rightPts(pts.begin() + mid + 1, pts.end());
    node->left = buildTree(leftPts, depth + 1);
    node->right = buildTree(rightPts, depth + 1);
    return node;
}

// Check if point inside query box
bool inBox(Point *p, array<pair<double, double>, 3> &box)
{
    for (int i = 0; i < 3; i++)
    {
        if (p->coords[i] < box[i].first || p->coords[i] > box[i].second)
            return false;
    }
    return true;
}

// Range query
void rangeQuery(RangeTreeNode *root, array<pair<double, double>, 3> &box,
                vector<int> &result, int depth)
{
    if (!root)
        return;
    Point *p = root->pt;
    if (inBox(p, box))
        result.push_back(p->index);

    int dim = root->dim;
    if (box[dim].first <= root->split)
        rangeQuery(root->left, box, result, depth + 1);
    if (box[dim].second >= root->split)
        rangeQuery(root->right, box, result, depth + 1);
}

// Trim whitespace
string trim(string s)
{
    size_t a = s.find_first_not_of(" \t\r\n");
    if (a == string::npos)
        return "";
    size_t b = s.find_last_not_of(" \t\r\n");
    return s.substr(a, b - a + 1);
}

int main()
{
    ifstream file("output_colors.csv"); // file with 5 cols: index,color,rb,rg,bg
    if (!file.is_open())
    {
        cerr << "Error: Could not open output_colors.csv\n";
        return 1;
    }

    string line;
    getline(file, line); // skip header

    vector<Point> points;
    while (getline(file, line))
    {
        if (line.empty())
            continue;
        stringstream ss(line);
        string c1, c2, c3, c4, c5;
        getline(ss, c1, ',');
        getline(ss, c2, ',');
        getline(ss, c3, ',');
        getline(ss, c4, ',');
        getline(ss, c5, ',');
        if (c1.empty() || c3.empty() || c4.empty() || c5.empty())
            continue;
        Point p;
        p.index = stoi(trim(c1));
        p.coords[0] = stod(trim(c3)); // rb
        p.coords[1] = stod(trim(c4)); // rg
        p.coords[2] = stod(trim(c5)); // bg
        points.push_back(p);
    }
    file.close();

    // convert to pointers for build
    vector<Point *> pts;
    for (auto &p : points)
        pts.push_back(&p);

    RangeTreeNode *root = buildTree(pts, 0);

    // Query loop
    unordered_map<int, Point *> indexToPoint;
    for (auto &p : points)
        indexToPoint[p.index] = &p;

    cout << "Enter queries: index x   (-1 -1 to exit)\n";
    while (true)
    {
        int qidx;
        double x;
        if (!(cin >> qidx >> x))
            break;
        if (qidx == -1 && x == -1)
            break;

        auto it = indexToPoint.find(qidx);
        if (it == indexToPoint.end())
        {
            cout << "Index not found.\n";
            continue;
        }
        Point *base = it->second;

        array<pair<double, double>, 3> box;
        for (int i = 0; i < 3; i++)
        {
            box[i] = {base->coords[i] - x, base->coords[i] + x};
        }

        vector<int> result;
        rangeQuery(root, box, result, 0);

        cout << "Indices in range: ";
        if (result.empty())
            cout << "None";
        else
            for (int id : result)
                cout << id << " ";
        cout << "\n";
    }

    return 0;
}
