#include <iostream>
#include <algorithm>
using namespace std;
class SparseMatrix {
private:
    struct Node {
        int row;
        int col;
        int value;

        Node* right;
        Node* down;
        Node* next;

        Node(int r = 0, int c = 0, int v = 0) {
            row = r;
            col = c;
            value = v;
            right = this;
            down = this;
            next = this;
        }
    };
    Node* head;
    Node** headers;
    int rows;
    int cols;
    int terms;
    // Initialize matrix
    void initialize(int r, int c) {
        rows = r;
        cols = c;
        terms = 0;
        head = new Node(rows, cols, 0);
        int count = max(rows, cols);
        headers = new Node * [count];
        for (int i = 0; i < count; i++) {
            headers[i] = new Node();
            headers[i]->right = headers[i];
            headers[i]->down = headers[i];
        }
        // Connect header nodes
        Node* previous = head;
        for (int i = 0; i < count; i++) {
            previous->next = headers[i];
            previous = headers[i];
        }
        previous->next = head;
    }
    // Delete all nodes
    void clear() {
        if (head == nullptr) {
            return;
        }
        for (int i = 0; i < rows; i++)
        {
            Node* current = headers[i]->right;
            while (current != headers[i])
            {
                Node* temp = current;
                current = current->right;
                delete temp;
            }
        }
        int count = max(rows, cols);
        for (int i = 0; i < count; i++)
        {
            delete headers[i];
        }
        delete[] headers;
        delete head;
        head = nullptr;
        headers = nullptr;
        rows = 0;
        cols = 0;
        terms = 0;
    }
    // Insert or update element
    void insert(int r, int c, int value)
    {
        if (r < 0 || r >= rows || c < 0 || c >= cols)
        {
            cout << "Invalid position!" << endl;
            return;
        }
        Node* rowPrev = headers[r];
        while (rowPrev->right != headers[r] && rowPrev->right->col < c)
        {
            rowPrev = rowPrev->right;
        }
        Node* existing = rowPrev->right;
        if (existing != headers[r] && existing->col == c)
        {
            if (value != 0)
            {
                existing->value = value;
            }
            else
            {
                Node* colPrev = headers[c];
                while (colPrev->down != existing)
                {
                    colPrev = colPrev->down;
                }
                rowPrev->right = existing->right;
                colPrev->down = existing->down;
                delete existing;
                terms--;
            }
            return;
        }
        if (value == 0)
        {
            return;
        }
        Node* colPrev = headers[c];
        while (colPrev->down != headers[c] && colPrev->down->row < r)
        {
            colPrev = colPrev->down;
        }
        Node* newNode = new Node(r, c, value);
        newNode->right = rowPrev->right;
        rowPrev->right = newNode;
        newNode->down = colPrev->down;
        colPrev->down = newNode;
        terms++;
    }
    // Get element value
    int getValue(int r, int c) const
    {
        Node* current = headers[r]->right;
        while (current != headers[r] && current->col < c)
        {
            current = current->right;
        }
        if (current != headers[r] && current->col == c)
        {
            return current->value;
        }
        return 0;
    }
public:
    // Default constructor
    SparseMatrix()
    {
        head = nullptr;
        headers = nullptr;
        initialize(0, 0);
    }
    // Constructor
    SparseMatrix(int r, int c)
    {
        head = nullptr;
        headers = nullptr;
        initialize(r, c);
    }
    // Copy constructor
    SparseMatrix(const SparseMatrix& other)
    {
        head = nullptr;
        headers = nullptr;
        initialize(other.rows, other.cols);
        for (int i = 0; i < other.rows; i++)
        {
            Node* current = other.headers[i]->right;
            while (current != other.headers[i])
            {
                insert(current->row, current->col, current->value);
                current = current->right;
            }
        }
    }
    // Assignment operator
    SparseMatrix& operator=(const SparseMatrix& other)
    {
        if (this == &other)
        {
            return *this;
        }
        clear();
        initialize(other.rows, other.cols);
        for (int i = 0; i < other.rows; i++)
        {
            Node* current = other.headers[i]->right;
            while (current != other.headers[i])
            {
                insert(current->row, current->col, current->value);
                current = current->right;
            }
        }
        return *this;
    }
    // Destructor
    ~SparseMatrix()
    {
        clear();
    }
    // Input operator
    friend istream& operator>>(istream& in, SparseMatrix& m)
    {
        int r, c;
        in >> r >> c;
        if (!in)
        {
            return in;
        }
        if (r < 0 || c < 0)
        {
            cout << "Invalid matrix size!" << endl;
            in.setstate(ios::failbit);
            return in;
        }
        SparseMatrix temp(r, c);
        for (int i = 0; i < r; i++)
        {
            for (int j = 0; j < c; j++)
            {
                int value;
                in >> value;
                if (!in)
                {
                    return in;
                }
                if (value != 0)
                {
                    temp.insert(i, j, value);
                }
            }
        }
        m = temp;
        return in;
    }
    // Output operator
    friend ostream& operator<<(ostream& out, const SparseMatrix& m)
    {
        out << "Rows: " << m.rows << endl;
        out << "Columns: " << m.cols << endl;
        out << "Nonzero terms: " << m.terms << endl;
        for (int i = 0; i < m.rows; i++)
        {
            Node* current = m.headers[i]->right;
            for (int j = 0; j < m.cols; j++)
            {
                if (current != m.headers[i] && current->col == j)
                {
                    out << current->value << " ";
                    current = current->right;
                }
                else
                {
                    out << 0 << " ";
                }
            }
            out << endl;
        }
        return out;
    }
    // Matrix addition
    SparseMatrix operator+(const SparseMatrix& b) const
    {
        if (rows != b.rows || cols != b.cols)
        {
            cout << "Addition error: matrix sizes do not match!" << endl;
            return SparseMatrix();
        }
        SparseMatrix result(rows, cols);
        for (int i = 0; i < rows; i++)
        {
            Node* a = headers[i]->right;
            Node* bb = b.headers[i]->right;
            while (a != headers[i] || bb != b.headers[i])
            {
                if (bb == b.headers[i] || (a != headers[i] && a->col < bb->col))
                {
                    result.insert(i, a->col, a->value);
                    a = a->right;
                }
                else if (a == headers[i] || bb->col < a->col)
                {
                    result.insert(i, bb->col, bb->value);
                    bb = bb->right;
                }
                else
                {
                    int sum = a->value + bb->value;
                    if (sum != 0)
                    {
                        result.insert(i, a->col, sum);
                    }
                    a = a->right;
                    bb = bb->right;
                }
            }
        }
        return result;
    }
    // Matrix multiplication
    SparseMatrix operator*(const SparseMatrix& b) const
    {
        if (cols != b.rows)
        {
            cout << "Multiplication error: matrix sizes do not match!" << endl;
            return SparseMatrix();
        }
        SparseMatrix result(rows, b.cols);
        for (int i = 0; i < rows; i++)
        {
            Node* a = headers[i]->right;
            while (a != headers[i])
            {
                int k = a->col;
                Node* bb = b.headers[k]->right;
                while (bb != b.headers[k])
                {
                    int j = bb->col;
                    int oldValue = result.getValue(i, j);
                    int newValue = oldValue + a->value * bb->value;
                    result.insert(i, j, newValue);
                    bb = bb->right;
                }
                a = a->right;
            }
        }
        return result;
    }
    SparseMatrix Transpose() const //轉置矩陣
    {
        SparseMatrix result(cols, rows);
        for (int i = 0; i < rows; i++)
        {
            Node* current = headers[i]->right;
            while (current != headers[i])
            {
                result.insert(current->col, current->row, current->value);
                current = current->right;
            }
        }
        return result;
    }
};
int main()
{
    SparseMatrix A, B;
    int choice;
    cout << "Enter Matrix A:" << endl;//輸入A矩陣
    cout << "Enter rows and columns, then matrix values:" << endl;
    if (!(cin >> A))
    {
        cout << "Invalid input for Matrix A!" << endl;
        return 1;
    }
    cout << "\nEnter Matrix B:" << endl;//輸入B矩陣
    cout << "Enter rows and columns, then matrix values:" << endl;
    if (!(cin >> B))
    {
        cout << "Invalid input for Matrix B!" << endl;
        return 1;
    }
    do
    {
        cout << "\n========== Sparse Matrix Menu ==========" << endl;//選單
        cout << "1. Display Matrix A" << endl;
        cout << "2. Display Matrix B" << endl;
        cout << "3. Add Matrices (A + B)" << endl;
        cout << "4. Multiply Matrices (A * B)" << endl;
        cout << "5. Transpose Matrix A" << endl;
        cout << "6. Transpose Matrix B" << endl;
        cout << "7. Exit" << endl;
        cout << "========================================" << endl;
        cout << "Enter your choice: ";
        if (!(cin >> choice))
        {
            cout << "Invalid choice! Please enter a number." << endl;
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }
        switch (choice)
        {
        case 1:
            cout << "\nMatrix A:" << endl;
            cout << A;
            break;
        case 2:
            cout << "\nMatrix B:" << endl;
            cout << B;
            break;
        case 3:
            cout << "\nA + B:" << endl;
            cout << A + B;
            break;
        case 4:
            cout << "\nA * B:" << endl;
            cout << A * B;
            break;
        case 5:
            cout << "\nTranspose of A:" << endl;
            cout << A.Transpose();
            break;
        case 6:
            cout << "\nTranspose of B:" << endl;
            cout << B.Transpose();
            break;
        case 7:
            cout << "\nProgram ended." << endl;
            break;
        default:
            cout << "\nInvalid choice! Please enter 1 to 7." << endl;
        }
    } while (choice != 7);
    return 0;
}