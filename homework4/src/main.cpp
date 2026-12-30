#include <algorithm>
#include <cmath>
#include <cstring>
#include <iostream>

using namespace std;

class Matrix {
private:
    struct Node {
        Node* down;     
        Node* right;   
        bool isHead;    
        int row;
        int col;
        double value;
        Node* next;     

        Node(bool head = false, int r = 0, int c = 0, double v = 0.0)
            : down(this), right(this), isHead(head), row(r), col(c), value(v), next(nullptr) {
        }
    };

    Node* headnode; 
    int rows;
    int cols;
    int terms;

    
    void initHeaders(int r, int c) {
        rows = r;
        cols = c;
        terms = 0;

        headnode = new Node(true, rows, cols, 0.0);
        int hCount = max(rows, cols);
        Node* prev = headnode;

        for (int i = 0; i < hCount; ++i) {
            Node* h = new Node(true, i, i, 0.0);
            prev->next = h;
            prev = h;
        }
        prev->next = headnode;
    }

    
    Node* getHeader(int idx) const {
        Node* cur = headnode->next;
        for (int i = 0; i < idx; ++i) cur = cur->next;
        return cur;
    }

    
    void clearAll() {
        if (!headnode) return;

        int hCount = max(rows, cols);
        Node** headers = new Node * [hCount];
        Node* cur = headnode->next;
        for (int i = 0; i < hCount; ++i) {
            headers[i] = cur;
            cur = cur->next;
        }

       
        for (int r = 0; r < rows; ++r) {
            Node* h = headers[r];
            Node* p = h->right;
            while (p != h) {
                Node* nxt = p->right;
                delete p;
                p = nxt;
            }
        }

        for (int i = 0; i < hCount; ++i) delete headers[i];
        delete[] headers;

        delete headnode;
        headnode = nullptr;
        rows = cols = terms = 0;
    }

  
    void appendNode(int r, int c, double v, Node** rowTail, Node** colTail) {
        if (fabs(v) < 1e-12) return;

        Node* hRow = getHeader(r);
        Node* hCol = getHeader(c);
        Node* p = new Node(false, r, c, v);

        rowTail[r]->right = p;
        p->right = hRow;
        rowTail[r] = p;

        colTail[c]->down = p;
        p->down = hCol;
        colTail[c] = p;

        ++terms;
    }

    
    void copyFrom(const Matrix& a) {
        initHeaders(a.rows, a.cols);

        Node** rowTail = new Node * [rows];
        Node** colTail = new Node * [cols];
        for (int r = 0; r < rows; ++r) rowTail[r] = getHeader(r);
        for (int c = 0; c < cols; ++c) colTail[c] = getHeader(c);

        for (int r = 0; r < a.rows; ++r) {
            Node* h = a.getHeader(r);
            for (Node* p = h->right; p != h; p = p->right) {
                appendNode(p->row, p->col, p->value, rowTail, colTail);
            }
        }

        headnode->value = terms;
        delete[] rowTail;
        delete[] colTail;
    }

   
    Matrix addSub(const Matrix& b, int sign) const {
        Matrix res;
        if (rows != b.rows || cols != b.cols) {
            cerr << "Dimension mismatch in +/-.\n";
            res.initHeaders(0, 0);
            return res;
        }

        res.initHeaders(rows, cols);
        Node** rowTail = new Node * [rows];
        Node** colTail = new Node * [cols];
        for (int r = 0; r < rows; ++r) rowTail[r] = res.getHeader(r);
        for (int c = 0; c < cols; ++c) colTail[c] = res.getHeader(c);

        for (int r = 0; r < rows; ++r) {
            Node* hA = getHeader(r);
            Node* hB = b.getHeader(r);
            Node* p = hA->right;
            Node* q = hB->right;

            while (p != hA && q != hB) {
                if (p->col < q->col) {
                    res.appendNode(r, p->col, p->value, rowTail, colTail);
                    p = p->right;
                }
                else if (q->col < p->col) {
                    res.appendNode(r, q->col, sign * q->value, rowTail, colTail);
                    q = q->right;
                }
                else {
                    res.appendNode(r, p->col, p->value + sign * q->value, rowTail, colTail);
                    p = p->right;
                    q = q->right;
                }
            }
            while (p != hA) {
                res.appendNode(r, p->col, p->value, rowTail, colTail);
                p = p->right;
            }
            while (q != hB) {
                res.appendNode(r, q->col, sign * q->value, rowTail, colTail);
                q = q->right;
            }
        }

        res.headnode->value = res.terms;
        delete[] rowTail;
        delete[] colTail;
        return res;
    }

public:
    Matrix(int r = 0, int c = 0) : headnode(nullptr), rows(0), cols(0), terms(0) {
        initHeaders(r, c);
    }

 
    Matrix(const Matrix& a) : headnode(nullptr), rows(0), cols(0), terms(0) {
        copyFrom(a);
    }

 
    Matrix& operator=(const Matrix& a) {
        if (this == &a) return *this;
        clearAll();
        copyFrom(a);
        return *this;
    }

  
    ~Matrix() {
        clearAll();
    }

   
    Matrix operator+(const Matrix& b) const { return addSub(b, 1); }

   
    Matrix operator-(const Matrix& b) const { return addSub(b, -1); }

    
    Matrix operator*(const Matrix& b) const {
        Matrix res;
        if (cols != b.rows) {
            cerr << "Dimension mismatch in *.\n";
            res.initHeaders(0, 0);
            return res;
        }

        res.initHeaders(rows, b.cols);
        Node** rowTail = new Node * [res.rows];
        Node** colTail = new Node * [res.cols];
        for (int r = 0; r < res.rows; ++r) rowTail[r] = res.getHeader(r);
        for (int c = 0; c < res.cols; ++c) colTail[c] = res.getHeader(c);

        double* acc = new double[b.cols];
        bool* used = new bool[b.cols];

        for (int i = 0; i < rows; ++i) {
            memset(acc, 0, sizeof(double) * b.cols);
            memset(used, 0, sizeof(bool) * b.cols);

            Node* hA = getHeader(i);
            for (Node* p = hA->right; p != hA; p = p->right) {
                int k = p->col;
                Node* hB = b.getHeader(k);
                for (Node* q = hB->down; q != hB; q = q->down) {
                    acc[q->col] += p->value * q->value;
                    used[q->col] = true;
                }
            }

            for (int j = 0; j < b.cols; ++j) {
                if (used[j]) {
                    res.appendNode(i, j, acc[j], rowTail, colTail);
                }
            }
        }

        res.headnode->value = res.terms;
        delete[] acc;
        delete[] used;
        delete[] rowTail;
        delete[] colTail;
        return res;
    }

    
    Matrix Transpose() const {
        Matrix res;
        res.initHeaders(cols, rows);

        Node** rowTail = new Node * [res.rows];
        Node** colTail = new Node * [res.cols];
        for (int r = 0; r < res.rows; ++r) rowTail[r] = res.getHeader(r);
        for (int c = 0; c < res.cols; ++c) colTail[c] = res.getHeader(c);

        for (int r = 0; r < rows; ++r) {
            Node* h = getHeader(r);
            for (Node* p = h->right; p != h; p = p->right) {
                res.appendNode(p->col, p->row, p->value, rowTail, colTail);
            }
        }

        res.headnode->value = res.terms;
        delete[] rowTail;
        delete[] colTail;
        return res;
    }

    
    friend istream& operator>>(istream& is, Matrix& m) {
        int r, c, t;
        if (!(is >> r >> c >> t)) return is;

        m.clearAll();
        m.initHeaders(r, c);

        Node** rowTail = new Node * [r];
        Node** colTail = new Node * [c];
        for (int i = 0; i < r; ++i) rowTail[i] = m.getHeader(i);
        for (int j = 0; j < c; ++j) colTail[j] = m.getHeader(j);

        for (int k = 0; k < t; ++k) {
            int row, col;
            double val;
            is >> row >> col >> val;
            m.appendNode(row, col, val, rowTail, colTail);
        }

        m.headnode->value = m.terms;
        delete[] rowTail;
        delete[] colTail;
        return is;
    }

    
    friend ostream& operator<<(ostream& os, const Matrix& m) {
        os << m.rows << " " << m.cols << " " << m.terms << "\n";
        for (int r = 0; r < m.rows; ++r) {
            Node* h = m.getHeader(r);
            for (Node* p = h->right; p != h; p = p->right) {
                os << p->row << " " << p->col << " " << p->value << "\n";
            }
        }
        return os;
    }
};

int main() {
    Matrix A, B;
    if (!(cin >> A >> B)) return 0;

    cout << "A:\n" << A;
    cout << "B:\n" << B;

    Matrix C(A);
    Matrix D;
    D = B;

    cout << "C (copy of A):\n" << C;
    cout << "D (assigned B):\n" << D;
    cout << "A + B:\n" << (A + B);
    cout << "A - B:\n" << (A - B);
    cout << "A * B:\n" << (A * B);
    cout << "A^T:\n" << A.Transpose();
    return 0;
}
