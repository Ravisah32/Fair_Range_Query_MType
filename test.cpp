#include <bits/stdc++.h>
using namespace std;

struct Point
{
    vector<double> coords;
    int index;
    Point(double x, double y, int i)
    {
        coords = {x, y};
        index = i;
    }
};

struct RangeTreeNode
{
    int level;
    double split_val;
    int size;
    RangeTreeNode *left;
    RangeTreeNode *right;
    Point *curr;
    Point *min_point;

    RangeTreeNode(int lvl, double split, int sz,
                  RangeTreeNode *l, RangeTreeNode *r,
                  Point *c, Point *minp)
        : level(lvl), split_val(split), size(sz),
          left(l), right(r), curr(c), min_point(minp) {}
};

// Compare two points lexicographically
bool min_all(Point *a, Point *b)
{
    if (!a)
        return false;
    if (!b)
        return true;
    for (int i = 0; i < (int)a->coords.size(); i++)
    {
        if (a->coords[i] < b->coords[i])
            return true;
        if (a->coords[i] > b->coords[i])
            return false;
    }
    return false;
}

// Build tree
RangeTreeNode *build_tree(vector<Point *> &pts, int level, int last_dim, int total_levels)
{
    if (pts.empty())
        return nullptr;

    int dim = (level >= last_dim) ? level + 1 : level;
    if (level == total_levels - 1)
        dim = last_dim;

    sort(pts.begin(), pts.end(), [&](Point *a, Point *b)
         { return a->coords[dim] < b->coords[dim]; });

    int mid = pts.size() / 2;
    Point *curr = pts[mid];
    double split_val = curr->coords[dim];

    vector<Point *> left_pts(pts.begin(), pts.begin() + mid);
    vector<Point *> right_pts(pts.begin() + mid + 1, pts.end());

    RangeTreeNode *left = build_tree(left_pts, level, last_dim, total_levels);
    RangeTreeNode *right = build_tree(right_pts, level, last_dim, total_levels);

    Point *min_p = curr;
    if (left && min_all(left->min_point, min_p))
        min_p = left->min_point;
    if (right && min_all(right->min_point, min_p))
        min_p = right->min_point;

    return new RangeTreeNode(level, split_val, (int)pts.size(), left, right, curr, min_p);
}

// Query
void query_2d(RangeTreeNode *root, double x1, double x2, double y1, double y2, vector<Point *> &result)
{
    if (!root)
        return;

    double x = root->curr->coords[0];
    double y = root->curr->coords[1];

    if (x1 <= x && x <= x2 && y1 <= y && y <= y2)
    {
        result.push_back(root->curr);
    }

    if (x1 <= root->split_val)
    {
        query_2d(root->left, x1, x2, y1, y2, result);
    }
    if (x2 >= root->split_val)
    {
        query_2d(root->right, x1, x2, y1, y2, result);
    }
}

int main()
{
    // Example points (tree built once)
    vector<Point *> pts;
    pts.push_back(new Point(2, 7, 0));
    pts.push_back(new Point(5, 1, 1));
    pts.push_back(new Point(3, 9, 2));
    pts.push_back(new Point(7, 4, 3));
    pts.push_back(new Point(9, 6, 4));

    // Build 2D range tree only once
    RangeTreeNode *root = build_tree(pts, 0, 1, 2);

    cout << "Enter queries as: x1 x2 y1 y2 (enter -1 -1 -1 -1 to stop)\n";

    while (true)
    {
        double x1, x2, y1, y2;
        cin >> x1 >> x2 >> y1 >> y2;

        if (x1 == -1 && x2 == -1 && y1 == -1 && y2 == -1)
            break;

        vector<Point *> result;
        query_2d(root, x1, x2, y1, y2, result);

        cout << "Points in range [(" << x1 << "," << y1 << "), (" << x2 << "," << y2 << ")]:" << endl;
        for (auto p : result)
        {
            cout << "(" << p->coords[0] << ", " << p->coords[1] << ")" << endl;
        }
        if (result.empty())
        {
            cout << "No points found." << endl;
        }
    }

    return 0;
}
