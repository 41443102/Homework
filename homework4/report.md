# 41443102

# 作業四：環狀鏈結串列稀疏矩陣 SparseMatrix

## 題目：環狀鏈結串列稀疏矩陣 SparseMatrix

## 解題說明

這次作業要實作一個 `SparseMatrix` 類別，並使用含標頭節點的環狀鏈結串列來儲存稀疏矩陣。

稀疏矩陣就是大部分元素都是 0 的矩陣，例如：

```text
0 0 5
0 0 0
3 0 7
```

一般二維陣列會儲存全部 9 個位置，但稀疏矩陣只需要記錄 3 個非零元素：

```text
(row, col, value)
(0, 2, 5)
(2, 0, 3)
(2, 2, 7)
```

這次使用 `right` 和 `down` 兩個指標，分別連接同一列和同一行的非零元素，並透過 Header Node 形成環狀鏈結串列。

### 題目要求的功能

| 功能 | 函式 |
|---|---|
| 輸入矩陣 | `operator>>` |
| 輸出矩陣 | `operator<<` |
| 矩陣加法 | `operator+` |
| 矩陣乘法 | `operator*` |
| 建構子 | `SparseMatrix()` |
| 解構子 | `~SparseMatrix()` |
| 矩陣轉置 | `Transpose()` |

另外也實作複製建構子、指定運算子，以及選單功能，方便測試。

---

## 我的想法 How to do?

### ① 使用 Node 儲存非零元素

每個節點需要記錄位置、數值和指標。

```cpp
struct Node {
    int row, col, value;
    Node* right;
    Node* down;
    Node* next;
};
```

- `row`：列座標。
- `col`：行座標。
- `value`：非零數值。
- `right`：同一列的下一個節點。
- `down`：同一行的下一個節點。
- `next`：連接 Header Node。

這次額外使用 `next` 連接標頭節點，避免和 `right` 的用途衝突。

### ② 使用環狀鏈結串列

每一列和每一行都有 Header Node。

當串列沒有資料時，標頭節點會指向自己。

例如：

```text
Header0 -> A -> B -> Header0
```

當指標走回 Header Node，就代表這一列已經走完。

### ③ 插入非零元素

`insert()` 是這次最重要的函式。

插入新節點時，需要同時更新橫向和縱向串列。

```cpp
newNode->right = rowPrev->right;
rowPrev->right = newNode;

newNode->down = colPrev->down;
colPrev->down = newNode;
```

前兩行處理橫向，後兩行處理縱向。

如果插入的位置已經有數字，就更新原本的節點；如果新數值是 0，就不需要儲存。

### ④ 矩陣加法

加法需要兩個矩陣大小相同。

因為每一列的節點已經按照行座標排列，所以可以使用兩個指標一起走訪。

- A 的行座標比較小，先放 A。
- B 的行座標比較小，先放 B。
- 位置相同，就將數值相加。

如果相加後等於 0，就不建立節點。

### ⑤ 矩陣乘法

矩陣乘法不是相同位置直接相乘，而是 A 的一整列乘上 B 的一整行。

公式：

```text
C[i][j] = A[i][k] × B[k][j] 的總和
```

程式會找出 A 的非零元素，再尋找 B 對應的列，將乘積累加到結果矩陣。

### ⑥ 矩陣轉置

轉置就是交換列和行。

例如：

```text
原本：
1 2 3
4 5 6

轉置：
1 4
2 5
3 6
```

程式只需要交換座標：

```cpp
result.insert(current->col, current->row, current->value);
```

### ⑦ 加入選單

為了方便測試，我把程式改成先輸入 A 和 B，再選擇功能。

| 選項 | 功能 |
|---|---|
| 1 | 顯示 A |
| 2 | 顯示 B |
| 3 | A + B |
| 4 | A × B |
| 5 | A 的轉置 |
| 6 | B 的轉置 |
| 7 | 結束 |

這樣不用每次計算完就重新執行程式。

---

## 程式實作

### 完整程式碼

```cpp
#include <iostream>
#include <algorithm>
using namespace std;

class SparseMatrix {
private:
    struct Node {
        int row, col, value;
        Node* right;
        Node* down;
        Node* next;

        Node(int r = 0, int c = 0, int v = 0)
            : row(r), col(c), value(v) {
            right = down = next = this;
        }
    };

    Node* head;
    Node** headers;
    int rows, cols, terms;

    // Initialize matrix
    void initialize(int r, int c) {
        rows = r;
        cols = c;
        terms = 0;

        head = new Node(rows, cols, 0);

        int count = max(rows, cols);
        headers = new Node*[count];

        for (int i = 0; i*< count; i++) {
            header*[i] = new Node();
        }

*       Node* previous = head;

        for (int i = 0; i < count; i++) {
            previous->next = headers[i];
            previous = headers[i];
        }

        previous->next = head;
    }

    // Delete all nodes
    void clear() {
        if (head == nullptr) return;

        for (int i = 0; i < rows; i++) {
            Node* current = headers[i]->right;

            while (current != headers[i]) {
                Node* temp = current;
                current = current->right;
                delete temp;
            }
        }

        int count = max(rows, cols);

        for (int i = 0; i < count; i++) {
            delete headers[i];
        }

        delete[] headers;
        delete head;

        head = nullptr;
        headers = nullptr;
        rows = cols = terms = 0;
    }

    // Insert or update element
    void insert(int r, int c, int value) {
        if (r < 0 || r >= rows || c < 0 || c >= cols) {
            cout << "Invalid position!" << endl;
            return;
        }

        Node* rowPrev = headers[r];

        while (rowPrev->right != headers[r] &&
               rowPrev->right->col < c) {
            rowPrev = rowPrev->right;
        }

        Node* existing = rowPrev->right;

        if (existing != headers[r] && existing->col == c) {
            if (value != 0) {
                existing->value = value;
            }
            else {
                Node* colPrev = headers[c];

                while (colPrev->down != existing) {
                    colPrev = colPrev->down;
                }

                rowPrev->right = existing->right;
                colPrev->down = existing->down;

                delete existing;
                terms--;
            }
            return;
        }

        if (value == 0) return;

        Node* colPrev = headers[c];

        while (colPrev->down != headers[c] &&
               colPrev->down->row < r) {
            colPrev = colPrev->down;
        }

        Node* node = new Node(r, c, value);

        node->right = rowPrev->right;
        rowPrev->right = node;

        node->down = colPrev->down;
        colPrev->down = node;

        terms++;
    }

    // Get matrix value
    int getValue(int r, int c) const {
        Node* current = headers[r]->right;

        while (current != headers[r] &&
               current->col < c) {
            current = current->right;
        }

        if (current != headers[r] && current->col == c) {
            return current->value;
        }

        return 0;
    }

public:
    // Default constructor
    SparseMatrix() : head(nullptr), headers(nullptr) {
        initialize(0, 0);
    }

    // Constructor
    SparseMatrix(int r, int c) : head(nullptr), headers(nullptr) {
        initialize(r, c);
    }

    // Copy constructor
    SparseMatrix(const SparseMatrix& other)
        : head(nullptr), headers(nullptr) {

        initialize(other.rows, other.cols);

        for (int i = 0; i < other.rows; i++) {
            Node* p = other.headers[i]->right;

            while (p != other.headers[i]) {
                insert(p->row, p->col, p->value);
                p = p->right;
            }
        }
    }

    // Assignment operator
    SparseMatrix& operator=(const SparseMatrix& other) {
        if (this == &other) return *this;

        clear();
        in*tialize(other.rows, other.cols);

*       for (int i =*0; i < other.rows; i++) {
            Node* p = other.headers[i]->right;

            while (p != other.headers[i]) {
                insert(p->row, p->col, p->value);
                p = p->right;
            }
        }

        return *this;
    }

    // Destructor
   *~SparseMatrix() {
        clear();*    }

    int Rows() const {
    *   return rows;
    }

    int Col*() const {
        return cols;
  * }

    // Input operator
    frie*d istream& operator>>(*stream& in, SparseMatrix& m) {
   *    int r, c;

        if (!(in >>*r >> c)) return in;

        if*(r < 0 || c < 0) {
            in.*etstate*ios::failbit);
            return *n;
        }

        SparseMatrix*temp(r, c);

        for (int i =*0; i < r; i++) {
            for (*nt j = 0; j < c; j++) {
          *     int value;

               *if (!(in >> value)) return in;

  *             if (value != 0) {
   *                temp.insert(i, j, *alue);
                }
         *  }
       *}

        m = temp;
        retur* in*
    }

    // Output operator
   *friend ostream& operator<<(ostream* out, const SparseMatrix& m) {
   *    out*<< "Rows: " << m.rows << '\n';
   *    out << "*olumns: " << m.cols << '\n';
     *  out << "Nonzero*terms: " << m.terms << '\n';

    *   for (int i = 0; i < m.rows; i++) {
            Node* p = m.headers[i]->right;

            for (int j = 0; j < m.cols; j++) {
                if (p != m.headers[i] && p->col == j) {
                    out << p->value << ' ';
                    p = p->right;
                }
                else {
                    out << 0 << ' ';
                }
            }

            out << '\n';
        }

        return out;
    }

    // Matrix addition
    SparseMatrix operator+(const SparseMatrix& b) const {
        if (rows != b.rows || cols != b.cols) {
            cout << "Addition error: sizes do not match!\n";
            return SparseMatrix();
        }

        SparseMatrix result(rows, cols);

        for (int i = 0; i < rows; i++) {
            Node* a = headers[i]->right;
            Node* bb = b.headers[i]->right;

            while (a != headers[i] || bb != b.headers[i]) {
                if (bb == b.headers[i] ||
                    (a != headers[i] && a->col < bb->col)) {

                    result.insert(i, a->col, a->value);
                    a = a->right;
                }
                else if (a == headers[i] || bb->col < a->col) {
                    result.insert(i, bb->col, bb->value);
                    bb = bb->right;
                }
                else {
                    int sum = a->value + bb->value;

                    if (sum != 0) {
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
    SparseMatrix operator*(const SparseMatrix& b) c*nst {
        if (cols != b.rows) *
            cout << "Multiplicati*n error: sizes do not match!\n";
 *          return SparseMatrix();
        }

        SparseMatrix result(rows, b.cols);

        for (int i = 0; i < rows; i++) {
            Node* a = headers[i]->right;

            while (a != headers[i]) {
                int k = a->col;
                Node* bb = b.headers[k]->right;

                while (bb != b.headers[k]) {
                    int j = bb->col;

                    int value = result.getValue(i, j)
                              + a->value * bb->value;

                    result.insert(i, j, value);

                    bb = bb->right;
                }

                a = a->right;
            }
        }

        return result;
    }

    // Matrix transpose
    SparseMatrix Transpose() const {
        SparseMatrix result(cols, rows);

        for (int i = 0; i < rows; i++) {
            Node* p = headers[i]->right;

            while (p != headers[i]) {
                result.insert(p->col, p->row, p->value);
                p = p->right;
            }
        }

        return result;
    }
};

int main() {
    SparseMatrix A, B;

    cout << "Enter Matrix A (rows cols, then values):\n";

    if (!(cin >> A)) {
        cout << "Invalid Matrix A!\n";
        return 1;
    }

    cout << "Enter Matrix B (rows cols, then values):\n";

    if (!(cin >> B)) {
        cout << "Invalid Matrix B!\n";
        return 1;
    }

    int choice = 0;

    do {
        cout << "\n========== Sparse Matrix Menu ==========\n";
        cout << "1. Display Matrix A\n";
        cout << "2. Display Matrix B\n";
        cout << "3. Add Matrices (A + B)\n";
        cout << "4. Multiply Matrices (A * B)\n";
        cout << "5. Transpose Matrix A\n";
        cout << "6. Transpose Matrix B\n";
        cout << "7. Exit\n";
        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            if (cin.eof()) break;

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Invalid choice!\n";
            continue;
        }

        switch (choice) {
        case 1:
            cout << "\nMatrix A:\n" << A;
            break;

        case 2:
            cout << "\nMatrix B:\n" << B;
            break;

        case 3:
            if (A.Rows() == B.Rows() && A.Cols() == B.Cols()) {
                cout << "\nA + B:\n" << A + B;
            }
            else {
                cout << "Addition error: sizes do not match!\n";
            }
            break;

        case 4:
            if (A.Cols() == B.Rows()) {
                cout << "\nA * B:\n" << A * B;
            }
            else {
                cout << "Multiplication error: sizes do not match!\n";
            }
            break;

        case 5:
            cout << "\nTranspose of A:\n" << A.Transpose();
            break;

        case 6:
            cout << "\nTranspose of B:\n" << B.Transpose();
            break;

        case 7:
            cout << "Program ended.\n";
            break;

        default:
            cout << "Please enter 1 to 7.\n";
        }

    } while (choice != 7);

    return 0;
}
```

---

## 一些重點

- **`friend`**：讓 `operator>>` 和 `operator<<` 可以存取類別的私有資料。
- **`Node** headers`**：使用動態指標陣列管理 Header Node。
- **環狀串列**：最後一個節點指回標頭，走回標頭就代表結束。
- **`new` 和 `delete`**：動態建立節點，使用完後釋放記憶體。
- **複製建構子**：避免兩個矩陣共用同一批節點。
- **`insert()`**：插入元素時，需要同時更新 `right` 和 `down`。

---

## 效能分析

令：

- `R`：矩陣列數。
- `C`：矩陣行數。
- `t`：非零元素數量。
- `tA`、`tB`：兩個矩陣的非零元素數量。
- `tR`：結果矩陣的非零元素數量。

### 時間複雜度

| 功能 | 時間複雜度 | 原因 |
|---|---|---|
| `initialize()` | O(max(R,C)) | 建立標頭節點 |
| `insert()` | O(R+C) | 尋找橫向和縱向位置 |
| `getValue()` | O(C) | 搜尋指定列 |
| `clear()` | O(t+max(R,C)) | 刪除所有節點 |
| `operator>>` | O(RC+t(R+C)) | 讀取矩陣並插入資料 |
| `operator<<` | O(RC) | 輸出完整矩陣 |
| `operator+` | O(tA+tB+tR(R+C)) | 合併兩個串列並插入結果 |
| `operator*` | 依非零元素分布而定 | 需要重複搜尋並更新結果 |
| `Transpose()` | O(t(R+C)+max(R,C)) | 交換座標後插入 |

### 空間複雜度

| 功能 | 空間複雜度 |
|---|---|
| 儲存矩陣 | O(t+max(R,C)) |
| 加法、乘法結果 | O(tR+max(結果列數,結果行數)) |
| 轉置 | O(t+max(R,C)) |
| `getValue()` 額外空間 | O(1) |

稀疏矩陣的優點是只儲存非零元素，但每個節點還需要座標和指標，因此不是所有矩陣都適合使用這種方式。

---

## 測試與驗證

### 測試案例

| 測試 | 目的 | 預期結果 |
|---|---|---|
| 1 | 基本加法 | 正常相加 |
| 2 | 基本乘法 | 正常相乘 |
| 3 | 非正方形矩陣 | 可以相乘 |
| 4 | 全零矩陣 | 非零項數為 0 |
| 5 | 加法相消 | 結果為 0 |
| 6 | 不同大小矩陣 | 顯示錯誤訊息 |
| 7 | 矩陣轉置 | 列和行交換 |

### 測試一：基本運算

輸入 A：

```text
2 2
1 0
0 2
```

輸入 B：

```text
2 2
3 4
0 5
```

**加法：**

```text
4 4
0 7
```

**乘法：**

```text
3 4
0 10
```

**A 的轉置：**

```text
1 0
0 2
```

### 測試二：非正方形矩陣

A：

```text
2 3
1 0 2
0 3 0
```

B：

```text
3 2
4 0
0 5
6 0
```

預期乘法：

```text
16 0
0 15
```

加法則會顯示尺寸不符合的錯誤訊息。

### 測試三：全零矩陣

A 和 B：

```text
2 2
0 0
0 0
```

預期加法和乘法都是：

```text
0 0
0 0
```

而且：

```text
Nonzero terms: 0
```

### 測試四：加法相消

A：

```text
2 2
5 0
0 3
```

B：

```text
2 2
-5 0
0 -3
```

預期加法：

```text
0 0
0 0
```

`Nonzero terms` 應該是 0。

---

## 手算驗證

假設：

```text
A:
1 0
0 2

B:
3 4
0 5
```

加法：

```text
1+3 = 4
0+4 = 4
0+0 = 0
2+5 = 7
```

乘法：

```text
左上：1×3 + 0×0 = 3
右上：1×4 + 0×5 = 4
左下：0×3 + 2×0 = 0
右下：0×4 + 2×5 = 10
```

結果與預期輸出一致。

---

## 效能量測

這次主要先分析時間複雜度，沒有另外記錄實際執行時間。

之後可以使用不同大小的矩陣，例如 `10×10`、`50×50`、`100×100`，並控制非零元素比例，測試加法、乘法和轉置的執行時間。

因為稀疏矩陣的效率會受到非零元素數量影響，所以不能只比較矩陣大小。

---

## 申論及開發報告

### 這次學到什麼

1. **矩陣不一定要用二維陣列。** 如果矩陣有大量的 0，可以只儲存非零元素，減少不必要的資料。

2. **一個節點可以有多個連結方向。** 上次多項式只需要一個 `link`，這次使用 `right` 和 `down`，讓我更了解鏈結串列可以有不同的應用方式。

3. **插入節點需要注意資料的一致性。** 因為同一個節點同時存在於橫向和縱向串列，所以兩個方向都必須正確連接。

4. **矩陣乘法需要先理解數學規則。** 一開始容易把矩陣乘法當成對應位置相乘，後來透過手算才比較清楚程式的運作方式。

### 遇到的困難

- **Header Node 的連結方式。** 一開始使用 `right` 連接標頭節點，結果影響原本的列串列，後來改成使用額外的 `next` 指標。

- **雙重指標 `Node**`。** 剛開始不太理解兩個星號的用途，後來才知道可以用來管理一組節點指標。

- **矩陣乘法。** 因為需要對應不同的列和行，所以比加法更容易寫錯。

- **記憶體管理。** 每個非零節點同時被兩個方向的串列使用，因此刪除時必須避免重複釋放記憶體。

### 還可以更好的地方

1. **改善乘法效率。** 目前每次累加都需要呼叫 `getValue()` 和 `insert()`，之後可以減少重複搜尋。

2. **改善錯誤處理。** 可以增加更多輸入檢查，避免不合理的矩陣大小或數值造成問題。

3. **加入重新輸入功能。** 目前如果要更換矩陣，需要重新執行程式。

4. **改善 Header Node 設計。** 目前使用額外的 `next` 指標，之後可以研究更接近課本原始結構的寫法。

### 最後的總結

這次是第四份資料結構作業，和上次的多項式環狀鏈結串列相比，這次的稀疏矩陣又增加了不少難度。

上次只需要使用一個指標連接下一個節點，但這次每個非零元素都需要透過 `right` 和 `down` 連接不同方向的節點，所以在建立和插入節點時，需要考慮的事情也變多了。

我覺得這次比較困難的地方是 Header Node 的設計，以及矩陣乘法的計算方式。尤其是指標連結的部分，只要有一個地方接錯，就可能影響整個串列。

不過這次也讓我發現，資料結構不只是把資料存起來而已，還需要考慮使用什麼方式儲存比較有效率。像稀疏矩陣就不需要把所有的 0 都存進去，而是只記錄真正需要的非零元素。

雖然目前對指標和動態記憶體還沒有非常熟練，但經過這幾次作業，已經比一開始更能理解鏈結串列的運作方式。

整體來說，這次作業讓我對環狀鏈結串列有更進一步的認識，也學到如何把之前學過的資料結構應用在不同的問題上。
