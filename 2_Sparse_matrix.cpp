#include <iostream>
using namespace std;

class sparseMat {
public:
    int r, c, n;
    int triplet[50][3];

    sparseMat(int r1, int c1, int n1) {
        r = r1;
        c = c1;
        n = n1;

        triplet[0][0] = r;
        triplet[0][1] = c;
        triplet[0][2] = n;
    }

    bool insertMat();
    void displayMat();
    void additionMat(const sparseMat& T2);
    void transposeMat();
    void fast_transposeMat();
    void multiplication(const sparseMat& T2);
};

bool sparseMat::insertMat() {
    if (r <= 0 || c <= 0 || c > 50 || n < 0 || n > 49) {
        cout << "Invalid dimensions or number of nonzero elements\n";
        return false;
    }

    cout << "Enter row, column and value in row-wise order, starting from index 0:\n";

    for (int i = 1; i <= n; i++) {
        int row, col, value;
        if (!(cin >> row >> col >> value)) {
            return false;
        }

        if (row < 0 || row >= r || col < 0 || col >= c || value == 0) {
            cout << "Invalid triplet entry\n";
            return false;
        }

        if (i > 1 && (row < triplet[i - 1][0] ||
            (row == triplet[i - 1][0] && col <= triplet[i - 1][1]))) {
            cout << "Enter each position once, in row and column order\n";
            return false;
        }

        triplet[i][0] = row;
        triplet[i][1] = col;
        triplet[i][2] = value;
    }

    return true;
}

void sparseMat::displayMat() {
    for (int i = 0; i <= n; i++) {
        cout << triplet[i][0] << " "
             << triplet[i][1] << " "
             << triplet[i][2] << '\n';
    }
}

void sparseMat::additionMat(const sparseMat& T2) {
    if (r != T2.r || c != T2.c) {
        cout << "Addition not possible\n";
        return;
    }

    int result[100][3];
    int i = 1, j = 1, k = 1;

    while (i <= n && j <= T2.n) {
        if (triplet[i][0] == T2.triplet[j][0] &&
            triplet[i][1] == T2.triplet[j][1]) {
            int sum = triplet[i][2] + T2.triplet[j][2];

            if (sum != 0) {
                result[k][0] = triplet[i][0];
                result[k][1] = triplet[i][1];
                result[k][2] = sum;
                k++;
            }

            i++;
            j++;
        } else if (triplet[i][0] < T2.triplet[j][0] ||
                  (triplet[i][0] == T2.triplet[j][0] &&
                   triplet[i][1] < T2.triplet[j][1])) {
            for (int col = 0; col < 3; col++) {
                result[k][col] = triplet[i][col];
            }
            i++;
            k++;
        } else {
            for (int col = 0; col < 3; col++) {
                result[k][col] = T2.triplet[j][col];
            }
            j++;
            k++;
        }
    }

    while (i <= n) {
        for (int col = 0; col < 3; col++) {
            result[k][col] = triplet[i][col];
        }
        i++;
        k++;
    }

    while (j <= T2.n) {
        for (int col = 0; col < 3; col++) {
            result[k][col] = T2.triplet[j][col];
        }
        j++;
        k++;
    }

    result[0][0] = r;
    result[0][1] = c;
    result[0][2] = k - 1;

    for (int p = 0; p < k; p++) {
        cout << result[p][0] << " "
             << result[p][1] << " "
             << result[p][2] << '\n';
    }
}

void sparseMat::transposeMat() {
    sparseMat result(c, r, n);
    int k = 1;

    for (int col = 0; col < c; col++) {
        for (int j = 1; j <= n; j++) {
            if (triplet[j][1] == col) {
                result.triplet[k][0] = triplet[j][1];
                result.triplet[k][1] = triplet[j][0];
                result.triplet[k][2] = triplet[j][2];
                k++;
            }
        }
    }

    cout << "Transpose of matrix:\n";
    result.displayMat();
}

void sparseMat::fast_transposeMat() {
    sparseMat result(c, r, n);
    int total[50] = {0};
    int index[50];

    for (int i = 1; i <= n; i++) {
        int col = triplet[i][1];
        total[col]++;
    }

    index[0] = 1;
    for (int col = 1; col < c; col++) {
        index[col] = index[col - 1] + total[col - 1];
    }

    for (int i = 1; i <= n; i++) {
        int col = triplet[i][1];
        int pos = index[col];

        result.triplet[pos][0] = col;
        result.triplet[pos][1] = triplet[i][0];
        result.triplet[pos][2] = triplet[i][2];

        index[col]++;
    }

    cout << "Fast transpose of matrix:\n";
    result.displayMat();
}

void sparseMat::multiplication(const sparseMat& T2) {
    if (c != T2.r) {
        cout << "Multiplication not possible\n";
        return;
    }

    int spMulti[49 * 49 + 1][3];
    int m = 0;

    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= T2.n; j++) {
            if (triplet[i][1] == T2.triplet[j][0]) {
                int row = triplet[i][0];
                int col = T2.triplet[j][1];
                int value = triplet[i][2] * T2.triplet[j][2];
                int found = -1;

                for (int x = 1; x <= m; x++) {
                    if (spMulti[x][0] == row && spMulti[x][1] == col) {
                        found = x;
                        break;
                    }
                }

                if (found != -1) {
                    spMulti[found][2] += value;
                } else {
                    m++;
                    spMulti[m][0] = row;
                    spMulti[m][1] = col;
                    spMulti[m][2] = value;
                }
            }
        }
    }

    int nonzero = 0;
    for (int i = 1; i <= m; i++) {
        if (spMulti[i][2] != 0) {
            nonzero++;
        }
    }

    spMulti[0][0] = r;
    spMulti[0][1] = T2.c;
    spMulti[0][2] = nonzero;

    cout << spMulti[0][0] << " "
         << spMulti[0][1] << " "
         << spMulti[0][2] << '\n';

    for (int i = 1; i <= m; i++) {
        if (spMulti[i][2] != 0) {
            cout << spMulti[i][0] << " "
                 << spMulti[i][1] << " "
                 << spMulti[i][2] << '\n';
        }
    }
}

int main() {
    int rows, cols, nonzero;

    cout << "Enter rows, columns and number of nonzero elements for first matrix:\n";
    if (!(cin >> rows >> cols >> nonzero)) return 1;
    sparseMat T1(rows, cols, nonzero);
    if (!T1.insertMat()) return 1;

    cout << "Enter rows, columns and number of nonzero elements for second matrix:\n";
    if (!(cin >> rows >> cols >> nonzero)) return 1;
    sparseMat T2(rows, cols, nonzero);
    if (!T2.insertMat()) return 1;

    int choice;

    do {
        cout << "\n---- Menu ----\n";
        cout << "1. Display matrices\n";
        cout << "2. Add matrices\n";
        cout << "3. Transpose first matrix\n";
        cout << "4. Fast transpose first matrix\n";
        cout << "5. Multiply matrices\n";
        cout << "6. Exit\n";
        cout << "Enter choice: ";

        if (!(cin >> choice)) break;

        switch (choice) {
            case 1:
                cout << "Matrix 1:\n";
                T1.displayMat();
                cout << "Matrix 2:\n";
                T2.displayMat();
                break;

            case 2:
                cout << "Sparse matrix addition:\n";
                T1.additionMat(T2);
                break;

            case 3:
                T1.transposeMat();
                break;

            case 4:
                T1.fast_transposeMat();
                break;

            case 5:
                cout << "Sparse matrix multiplication:\n";
                T1.multiplication(T2);
                break;

            case 6:
                cout << "Exiting\n";
                break;

            default:
                cout << "Invalid choice\n";
        }
    } while (choice != 6);

    return 0;
}
