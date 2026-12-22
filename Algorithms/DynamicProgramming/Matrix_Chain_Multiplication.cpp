#include <iostream>
#include <vector>
#include <climits>
using namespace std;

void matrix_chain_multiplication(int n, const vector<int>& p, vector<vector<int>>& m, vector<vector<int>>& s)
{
    for (int len = 2; len <= n; ++len)
    {
        for (int i = 1; i <= n - len + 1; ++i)
        {
            int j = i + len - 1;
            m[i][j] = INT_MAX;
            for (int k = i; k < j; ++k)
            {
                int cost = m[i][k] + m[k + 1][j] + p[i - 1] * p[k] * p[j];
                if (cost < m[i][j])
                {
                    m[i][j] = cost;
                    s[i][j] = k;
                }
            }
        }
    }
}

void print_sequence(const vector<vector<int>>& s, int i, int j)
{
    if (i == j)
    {
        cout << "A" << i;
        return;
    }
    cout << "(";
    print_sequence(s, i, s[i][j]);
    print_sequence(s, s[i][j] + 1, j);
    cout << ")";
}

void print_matrix(const vector<vector<int>>& mat, int n)
{
    for (int i = 1; i <= n; ++i)
    {
        for (int j = 1; j <= n; ++j)
        {
            cout << mat[i][j] << "\t";
        }
        cout << "\n";
    }
}

int main()
{
    freopen("input.txt","r",stdin);
    freopen("output.txt","w",stdout);
    int n;
    //cout << "Please enter the number of matrices : ";
    cin >> n;

    vector<int> p(n + 1);
    //cout << "Enter the dimensions of matrices : ";
    for (int i = 0; i <= n; ++i)
        cin >> p[i];

    vector<vector<int>> m(n + 1, vector<int>(n + 1, 0));
    vector<vector<int>> s(n + 1, vector<int>(n + 1, 0));

    matrix_chain_multiplication(n, p, m, s);

    cout << "\nMinimum number of multiplication : " << m[1][n-1] << "\n";
    cout << "Optimal multiplication sequence : ";
    print_sequence(s, 1, n);
    cout << "\n\n";

    cout << "Cost Table (m):\n";
    print_matrix(m, n);

    cout << "\nSplit Table (s):\n";
    print_matrix(s, n);

    return 0;
}