# 41443102

作業三：環狀串列鏈結多項式Polynomial

# 題目：環狀串列鏈結多項式Polynomial

## 解題說明

這次要做一個 `Polynomial` 多項式類別，用**含標頭節點的環狀鏈結串列**來存，題目要我們做出下面這九個功能，並且測試它這樣

| 代號 | 功能 | 函式 |
|------|------|-----------|
| (a) | 輸入 | `operator>>` |
| (b) | 輸出 | `operator<<` |
| (c) | 複製建構子 | `Polynomial(const Polynomial& b)` |
| (d) | 指定運算子 | `operator=` |
| (e) | 解構子 | `~Polynomial()` |
| (f) | 加法 | `operator+` |
| (g) | 減法 | `operator-` |
| (h) | 乘法 | `operator*` |
| (i) | 代入求值 | `Evaluate` |

另外我們要依序實作底下的五個東西

1. `ChainNode`（節點，template）
2. `Chain`（環狀串列，template）
3. `ChainIterator`（迭代器，template）
4. `Polynomial`（多項式）
5. `Available Lists`（可用空間串列，**加分項**）

### 我的想法How to do?

**① 多項式要拆成一項一項的，** 多項式 `3x² + 2x` 可拆成 `3x²` 和 `2x`，每一項要記兩個數字，**係數**和**指數**，所以先寫一個 `Term`，裡面放 `coef`是係數和 `exp`指數。

**② 用鏈結串列把每一項連起來。**

- 一個節點（`ChainNode`）裡面放一項 `Term`，還有一個指標 `link`，指向下一個節點。
- 整個串列叫 `Chain`。
- 環狀的意思是最後一個節點的 `link` 會再指回最前面的節點，變成一個圈。
- 標頭節點（`head`）是放在最前面的一個特別節點。它自己不放資料，只是當起點和終點的記號，所以從它的下一個節點開始走，繞一圈又回到它，就表示走完了。

```text
空的串列：     head ─┐
                ↑────┘                  （標頭節點的 link 指回自己）

有資料的串列： head → [3|2] → [2|1] ─┐
                ↑────────────────────┘   （最後一個節點的 link 指回標頭節點）
```

**③ 迭代器用來走訪串列。** `ChainIterator` 是一個指著某個節點的東西，用起來跟指標很像`*it` 可以取出它指的那個節點裡的資料，`++it` 會讓它移到下一個節點。`Begin()` 回傳第一個有資料的節點，`End()` 回傳標頭節點，啊走到這裡就代表走完了。

**④ 加分項：可用空間串列（Available List）。** 節點不用的時候如果直接 `delete`，之後要用又得再 `new`，很浪費時間。所以我們把用不到的節點先接到一條可用空間串列我取名叫 `spare`，之後要新節點時，先從這條串列拿，沒有才 `new`。題目 (e) 說解構子要把所有節點還給可用空間串列，就是這個意思。因為我有另外記住最後一個節點（`tail`），所以 `Clear()` 可以把整串節點一次接到可用空間串列上，不用一個一個放。

**⑤ 因為指數由大排到小，所以加減法比上次簡單。** 上次用陣列，每丟一項進去都要從頭找有沒有同指數。這次兩個多項式都已經排好了，只要像「合併兩個已經排好的串列」一樣，用兩個迭代器 `pa`、`pb` 分別指著 a 和 b 目前比較的那一項，每次比較指數，一次走完就結束了。

- **加法和減法**：共用同一個函式 `Combine`，`sign` 是1就是加，是-1就是減。
- **乘法**：就是國中學的分配律，A的每一項去乘整個B，得到一個暫時的多項式，再加進答案裡。
- **求值**：每一項算係數× x的指數次方，全部加起來。
- **係數是 0 的項不存**：`Attach` 會把它擋掉，所以 `a - a` 會是空的串列，印出來就是 `0`。

### 舉例說明

假設 `a = 3x² + 2x`，`b = x + 5`。

**加法**（`pa` 指著 a 目前的項，`pb` 指著b目前的項，一起往後走）

```text
pa指3x²，pb指x → 指數2>1，先放3x²，pa 往後
pa指2x， pb指x → 指數一樣，2+1=3，放3x，pa、pb 都往後
pa走完了，pb指5 → 把剩下的5搬過來
答案3x² + 3x + 5
```

**減法**：走法一樣，只是遇到b的項要把係數變成負的。答案：`3x² + x - 5`。

**乘法**：

```text
a 的 3x² × (x + 5) = 3x³ + 15x² → 答案先變成 3x³ + 15x²
a 的 2x  × (x + 5) = 2x² + 10x  → 加進答案，15x² + 2x² = 17x²
答案：3x³ + 17x² + 10x
```

**求值**：把 `x = 2` 代進 `a`：`3×2² + 2×2 = 12 + 4 = 16`。

### 輸入格式

先輸入有幾項，再輸入每一項的係數、指數，**指數要由大到小**，例如 `3x¹⁴ + 2x⁸ + 1` 要輸入：

```text
3 3 14 2 8 1 0
```

第一個 `3` 是共有3項，後面是三組係數、指數：`3 14`、`2 8`、`1 0`。

## 程式實作

### 程式碼

```cpp
#include <iostream>
#include <cmath>     //要用pow()算次方的
using namespace std;
template <class T> class Chain;           
template <class T> class ChainIterator;   
struct Term {    
    int coef;    // 係數
    int exp;     // 指數
    Term(int c = 0, int e = 0)  
    {
        coef = c;
        exp = e;
    }
};
template <class T>
class ChainNode   //串列的節點 一個節點存一筆資料
{
    friend class Chain<T>;          
    friend class ChainIterator<T>;  
public:
    ChainNode() { link = 0; }   
private:
    T data;               
    ChainNode<T>* link;   
};
template <class T>
class ChainIterator   
{
public:
    ChainIterator(ChainNode<T>* start = 0) { cur = start; } 
    T& operator*() const { return cur->data; }       
    T* operator->() const { return &(cur->data); }   
    ChainIterator& operator++()   
    {
        cur = cur->link;
        return *this;
    }
    ChainIterator operator++(int)   
    {
        ChainIterator old = *this;
        cur = cur->link;
        return old;
    }
    bool operator!=(const ChainIterator& other) const { return cur != other.cur; }   //比較是不是指到不同節點
    bool operator==(const ChainIterator& other) const { return cur == other.cur; }   //比較是不是指到同一個節點
private:
    ChainNode<T>* cur;   //目前指到的節點 
};
template <class T>
class Chain   
{
public:
    typedef ChainIterator<T> iterator;   
    Chain()   
    {
        head = GetNode();
        head->link = head;
        tail = head;
    }
    Chain(const Chain& other)   //複製建構子
    {
        head = GetNode();
        head->link = head;
        tail = head;
        for (iterator it = other.Begin(); it != other.End(); ++it)
            InsertBack(*it);
    }
    Chain& operator=(const Chain& other)   //指定運算
    {
        if (this != &other)   
        {
            Clear();
            for (iterator it = other.Begin(); it != other.End(); ++it)
                InsertBack(*it);
        }
        return *this;
    }
    ~Chain()   //解構子
    {
        Clear();
        RetNode(head);
    }
    iterator Begin() const { return iterator(head->link); }   
    iterator End() const { return iterator(head); }           //標頭節點
    void InsertBack(const T& x) 
    {   
        ChainNode<T>* node = GetNode();   
        node->data = x;                   
        node->link = head;                
        tail->link = node;               
        tail = node;                    
    }
    void Clear()   
    {
        if (head->link != head)   //不是空串列才需要處理
        {
            tail->link = spare;     
            spare = head->link;    
            head->link = head;      
            tail = head;
        }
    }
    static void FreeAvailable()   //程式結束前，把可用空間串列的節點真的delete掉
    {
        while (spare != 0)
        {
            ChainNode<T>* temp = spare;
            spare = spare->link;
            delete temp;
        }
    }
private:
    ChainNode<T>* head;          //標頭節點
    ChainNode<T>* tail;          //最後一個節點
    static ChainNode<T>* spare;  //可用空間串列 所有Chain共用同一條
    static ChainNode<T>* GetNode()   
    {
        ChainNode<T>* node;
        if (spare != 0)
        {
            node = spare;            //可用空間串列拿第一個
            spare = spare->link;     //可用空間串列往後移一個
        }
        else
        {
            node = new ChainNode<T>; 
        }
        node->link = 0;
        return node;
    }
    static void RetNode(ChainNode<T>* node)   
    {
        node->link = spare;
        spare = node;
    }
};
template <class T>
ChainNode<T>* Chain<T>::spare = 0;   
class Polynomial   
{
    friend istream& operator>>(istream& is, Polynomial& x);          
    friend ostream& operator<<(ostream& os, const Polynomial& x);    
public:
    Polynomial() {}                                    //建構子
    Polynomial(const Polynomial& a);                   //複製建構子
    const Polynomial& operator=(const Polynomial& a);  //指定運算
    ~Polynomial();                                     //解構子
    Polynomial operator+(const Polynomial& b) const;   //加法
    Polynomial operator-(const Polynomial& b) const;   //減法
    Polynomial operator*(const Polynomial& b) const;   //乘法
    float Evaluate(float x) const;                     //代入x求值
private:
    Chain<Term> poly;   
    void Attach(int c, int e)   
    {
        if (c != 0) poly.InsertBack(Term(c, e));   //係數是0的項不存
    }
    Polynomial Combine(const Polynomial& b, int sign) const;   //加法和減法共用的函式
};
Polynomial::Polynomial(const Polynomial& a) : poly(a.poly) {}   //直接呼叫Chain的複製建構子
const Polynomial& Polynomial::operator=(const Polynomial& a)
{
    if (this != &a) poly = a.poly;   
    return *this;                    
}
Polynomial::~Polynomial()
{
    poly.Clear();   //把所有節點還給可用空間串列
}
istream& operator>>(istream& is, Polynomial& x)   
{
    int n;       //共幾項
    int c, e;    //c係數e指數
    is >> n;
    x.poly.Clear();         
    for (int i = 0; i < n; i++) 
    {
        is >> c >> e;
        x.Attach(c, e);       //一項一項接到串列後面
    }
    return is;
}
ostream& operator<<(ostream& os, const Polynomial& x)   
{
    Chain<Term>::iterator it = x.poly.Begin();   //從第一項開始
    if (it == x.poly.End())
    {   
        os << "0";
        return os;
    }
    bool isFirst = true;   
    for (; it != x.poly.End(); ++it) {
        int c = it->coef;   
        int e = it->exp;    
        if (isFirst)   
        {
            if (c < 0) os << "-";
        }
        else   //依正負印+或-
        {
            if (c < 0) os << " - ";
            else       os << " + ";
        }
        int absC = (c < 0) ? -c : c;               
        if (absC != 1 || e == 0) os << absC;       //係數是1又有x就不印1 只要印x就好)
        if (e >= 1) os << "x";                     //指數0不印x
        if (e > 1)  os << "^" << e;                
        isFirst = false;
    }
    return os;
}
Polynomial Polynomial::Combine(const Polynomial& b, int sign) const   //sign=1是加 sign=-1是減
{
    Polynomial result;   //存答案
    Chain<Term>::iterator pa = poly.Begin(), endA = poly.End();      //pa指向a目前比較的項
    Chain<Term>::iterator pb = b.poly.Begin(), endB = b.poly.End();  //pb指向b目前比較的項
    while (pa != endA && pb != endB)   //兩邊都還有項的時候
    {
        if (pa->exp == pb->exp)   
        {
            result.Attach(pa->coef + sign * pb->coef, pa->exp);
            ++pa;
            ++pb;
        }
        else if (pa->exp > pb->exp)   //a的指數比較大先放a的項
        {
            result.Attach(pa->coef, pa->exp);
            ++pa;
        }
        else   //b的指數比較大先放b的項
        {
            result.Attach(sign * pb->coef, pb->exp);
            ++pb;
        }
    }
    for (; pa != endA; ++pa) result.Attach(pa->coef, pa->exp);            
    for (; pb != endB; ++pb) result.Attach(sign * pb->coef, pb->exp);     
    return result;
}
Polynomial Polynomial::operator+(const Polynomial& b) const
{
    return Combine(b, 1);    //加法
}
Polynomial Polynomial::operator-(const Polynomial& b) const
{
    return Combine(b, -1);   //減法
}
Polynomial Polynomial::operator*(const Polynomial& b) const
{
    Polynomial result;   //剛開始是0
    for (Chain<Term>::iterator pa = poly.Begin(); pa != poly.End(); ++pa)   //a的每項
    {
        Polynomial temp;   // 暫存a的這一項然後乘以整個b
        for (Chain<Term>::iterator pb = b.poly.Begin(); pb != b.poly.End(); ++pb)   //b的每項
        {
            temp.Attach(pa->coef * pb->coef, pa->exp + pb->exp);   //係數相乘 指數相加
        }
        result = result + temp;   //加進答案 
    }
    return result;
}
float Polynomial::Evaluate(float x) const 
{
    float sum = 0;   //sum是總和
    for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it)   //每一項
    {
        sum = sum + it->coef * pow(x, it->exp);   //係數乘x的指數次方然後加到總和
    }
    return sum;
}
int main()
{
    {   
        Polynomial a, b;
        cout << "輸入多項式A:";
        cin >> a;
        cout << "輸入多項式B:";
        cin >> b;
        cout << "\nA(x)=" << a << endl;
        cout << "B(x)=" << b << endl;
        cout << "A+B=" << (a + b) << endl;
        cout << "A-B=" << (a - b) << endl;
        cout << "A*B=" << (a * b) << endl;
        Polynomial c(a);   //測試複製建構子
        Polynomial d;
        d = b;             //測試指定運算
        cout << "\n複製A得到C(x)=" << c << endl;
        cout << "指定B得到D(x)=" << d << endl;
        float x;
        cout << "\n輸入x值，計算A(x):";
        cin >> x;
        cout << "A(" << x << ") = " << a.Evaluate(x) << endl;
    }
    Chain<Term>::FreeAvailable();   
    return 0;
}
```

### 一些重點

- **有 `friend` 是因為**資料是私有的（`private`）。`ChainNode` 的 `data` 和 `link` 要讓 `Chain`、`ChainIterator` 讀，所以在 `ChainNode` 裡寫 `friend`；`Term` 的 `coef` 和 `exp` 要讓 `Polynomial` 和 `<<` 讀，所以在 `Term` 裡寫 `friend`。`<<` 不是 `Polynomial` 的成員函式，所以也要在 `Polynomial` 裡再寫一次 `friend`。
- **`Chain` 只有標頭節點的時候就是空的。** 空串列不是指向 `NULL`，而是標頭節點的 `link` 指回自己。所以走訪時「結束的條件」是**走回標頭節點**（`it != End()`），不是 `it != 0`。
- **`Polynomial` 的複製建構子很短，** 因為真正在管節點的是 `Chain`，已經在 `Chain` 裡寫好複製建構子和 `operator=`，`Polynomial` 只要呼叫它們就好，這樣不會變成兩個多項式共用同一串節點。
- **template 的 static 變數要在 class 外面再寫一次：** `spare` 是 `static`，所有 `Chain<Term>` 共用同一條可用空間串列，初始值要在 class 外面寫 `ChainNode<T>* Chain<T>::spare = 0;`，沒寫的話編譯會過不了。
- **`main` 裡多一層大括號：** 是為了讓 `a`、`b` 這些多項式先消失，最後再用 `FreeAvailable()` 把可用空間串列裡的節點真的 `delete` 掉，這樣才不會有記憶體洩漏。
- **`operator>>`、`operator<<` 最後要 `return in` / `return out` 是因為**這樣才能連著寫：`cout << "a = " << a << endl;`。

## 效能分析

下面的 `n` 是第一個多項式的項數，`m` 是第二個多項式的項數。

### 時間複雜度

| 功能 | 時間複雜度 | 原因 |
|------|-----------|----------|
| `InsertBack`接在最後面 | **O(1)** | 有記住最後一個節點 `tail`，直接接上去，不用從頭找 |
| `GetNode`、`RetNode` | **O(1)** | 從可用空間串列拿一個，或放一個進去，都只動最前面 |
| `Clear`清空 | **O(1)** | 整串節點一次接到可用空間串列，不用一個一個放 |
| 複製建構子、`operator=` | O(n) | 每一項複製一次 |
| 輸入 `>>` | O(k)，k 是輸入的項數 | 每輸入一項就接在最後面，接一次是 O(1) |
| 輸出 `<<` | O(n) | 每一項印一次 |
| 加法 `+`、減法 `-` | **O(n + m)** | `pa`、`pb` 各走一遍，不會走回頭路 |
| 乘法 `*` | O(n × (n + m))，n = m 時是 **O(n²)** | A 每一項都要做一個暫時多項式 O(m)，再加進答案 O(答案長度 + m)，答案最多 n+m−1 項 |
| `Evaluate`求值 | **O(n)** | 每一項算一次，把 `pow` 當成一步 |

### 空間複雜度

| 功能 | 空間複雜度 | 原因 |
|------|-----------|----------|
| 一個多項式 | O(n) | n 項就要 n 個節點 |
| 加法、減法 | O(n + m) | 答案最多 n+m 項 |
| 乘法 | O(n + m) | 答案最多 n+m−1 項，過程中的暫時多項式最多 m 項 |
| `Evaluate` | O(1) | 只用一個變數 `s` 存總和 |
| 可用空間串列 `spare` | 最多是用過的節點數 | 回收的節點先留著等下次用，程式結束前用 `FreeAvailable()` 真的刪掉 |

這次 `+`、`-`、`*` 的參數都是 `const Polynomial&`傳參考

## 測試與驗證

### 測試案例

| 測試 | 輸入 a | 輸入 b | a + b | a − b | a × b |
|------|--------|--------|-------|-------|-------|
| 1 老師題目的格式 | `3x¹⁴+2x⁸+1` | `8x¹⁴−3x¹⁰+10x⁶` | `11x^14 - 3x^10 + 2x^8 + 10x^6 + 1` | `-5x^14 + 3x^10 + 2x^8 - 10x^6 + 1` | `24x^28 - 9x^24 + 16x^22 + 30x^20 - 6x^18 + 28x^14 - 3x^10 + 10x^6` |
| 2 一般情況 | `3x²+2x` | `x+5` | `3x^2 + 3x + 5` | `3x^2 + x - 5` | `3x^3 + 17x^2 + 10x` |
| 3 完全相消 | `3x²+2x` | `−3x²−2x` | `0` | `6x^2 + 4x` | `-9x^4 - 12x^3 - 4x^2` |
| 4 其中一個是 0（0 項） | `0` | `x+5` | `x + 5` | `-x - 5` | `0` |
| 5 兩數和差 | `x+1` | `x−1` | `2x` | `2` | `x^2 - 1` |
| 6 係數 1、−1和常數 | `x³−x+4` | `1` | `x^3 - x + 5` | `x^3 - x + 3` | `x^3 - x + 4` |
| 7 五項乘一項 | `x⁴+x³+x²+x+1` | `x` | `x^4 + x^3 + x^2 + 2x + 1` | `x^4 + x^3 + x^2 + 1` | `x^5 + x^4 + x^3 + x^2 + x` |

- 測試 3 是為了確認相加變成0的項不會留在串列裡，結果印出 `0`，沒有多餘的 `0x^2`。
- 測試 4 是為了確認空的多項式也能正常加減乘。
- 測試 5 的 `x^2 - 1`，中間的 `x` 有消掉，代表同指數合併是對的。
- 測試 6 是為了確認輸出時，係數1不會印成 `1x`，負的係數會印成 ` - ` 而不是 `+ -`。

### 執行範例（測試 1）

編譯與執行：

```shell
$ g++ -std=c++17 -o poly polynomial.cpp
$ ./poly
```

輸入：

```text
3 3 14 2 8 1 0
3 8 14 -3 10 10 6
```

輸出：

```text
a = 3x^14 + 2x^8 + 1
b = 8x^14 - 3x^10 + 10x^6
a + b = 11x^14 - 3x^10 + 2x^8 + 10x^6 + 1
a - b = -5x^14 + 3x^10 + 2x^8 - 10x^6 + 1
a * b = 24x^28 - 9x^24 + 16x^22 + 30x^20 - 6x^18 + 28x^14 - 3x^10 + 10x^6
c = 3x^14 + 2x^8 + 1
d = 8x^14 - 3x^10 + 10x^6
a(2) = 49665
```

### 手算驗證

- 求值：`3×2¹⁴ + 2×2⁸ + 1 = 3×16384 + 2×256 + 1 = 49152 + 512 + 1 = 49665`，跟程式一樣。
- 加法：`x¹⁴`是3+8=11，`x¹⁰` 只有b有，是−3，`x⁸` 只有a有，是2，`x⁶` 只有b有，是10，最後的常數是 1。
- **有一個很好用的檢查方法是把x=1代進去。** 因為1的幾次方都是1，所以所有係數加起來就是x=1的答案。
  - a(1) = 3+2+1 = 6，b(1) = 8−3+10 = 15
  - 加法：11−3+2+10+1 = 21 = 6+15 ✔
  - 減法：−5+3+2−10+1 = −9 = 6−15 ✔
  - 乘法：24−9+16+30−6+28−3+10 = 90 = 6×15 ✔
- 乘法的頭尾，最前面是 `3x¹⁴ × 8x¹⁴ = 24x²⁸`，最後面是 `1 × 10x⁶ = 10x⁶`，也都對。

### 小結論

- 加、減、乘的結果跟手算一致，連x=1的檢查也全部通過。
- 係數變0的項不會被存起來，空的多項式會印成 `0`。
- 輸出的格式有把 `1x`、`+ -` 這種怪怪的處理掉了。

## 效能量測

### 怎麼量

用 `<chrono>` 計時，每次做兩個n項的多項式（`1 + x + x² + ... + x^(n-1)`），因為 `+`、`-`、`Evaluate` 太快了，一次量不準，所以我每種都重複做200次再取平均，這樣重複量 5 輪，最後再平均一次`*` 比較慢，每輪做一次。

把 `main` 換成下面這段就可以量，然後記得最上面加 `#include <chrono>`、`#include <sstream>`、`#include <cstdio>`：

```cpp
#include <chrono>
#include <sstream>
#include <cstdio>

Polynomial make(int n)   //做 1 + x + ... + x^(n-1)，指數由大到小輸入
{
    ostringstream s;
    s << n;
    for (int i = n - 1; i >= 0; i--) s << " 1 " << i;
    istringstream in(s.str());
    Polynomial p;
    in >> p;
    return p;
}

int main()
{
    using namespace std::chrono;
    int sizes[] = {100, 200, 400, 800, 1600};
    for (int n : sizes)
    {
        Polynomial a = make(n), b = make(n);
        const int R = 5;
        double tadd = 0, tsub = 0, tmul = 0, teval = 0;
        volatile float sink = 0;
        for (int r = 0; r < R; r++)
        {
            auto t0 = steady_clock::now();
            for (int k = 0; k < 200; k++) { Polynomial c = a + b; }
            tadd += duration<double, milli>(steady_clock::now() - t0).count() / 200;

            t0 = steady_clock::now();
            for (int k = 0; k < 200; k++) { Polynomial c = a - b; }
            tsub += duration<double, milli>(steady_clock::now() - t0).count() / 200;

            t0 = steady_clock::now();
            Polynomial d = a * b;
            tmul += duration<double, milli>(steady_clock::now() - t0).count();

            t0 = steady_clock::now();
            for (int k = 0; k < 200; k++) { sink = a.Evaluate(1.0001f); }
            teval += duration<double, milli>(steady_clock::now() - t0).count() / 200;
        }
        printf("n=%d Add=%.4f Sub=%.4f Mult=%.3f Eval=%.5f\n",
               n, tadd / R, tsub / R, tmul / R, teval / R);
    }
    Chain<Term>::FreeAvailable();
}
```

### 量測結果

（編譯方式：`g++ -std=c++17 -O0`，單位是毫秒 ms）

| n（項數） | Add | Sub | Mult | Eval |
|-----------|-----|-----|------|------|
| 100 | 0.0027 | 0.0022 | 0.836 | 0.00267 |
| 200 | 0.0047 | 0.0049 | 2.916 | 0.00495 |
| 400 | 0.0098 | 0.0080 | 11.815 | 0.01009 |
| 800 | 0.0203 | 0.0168 | 46.074 | 0.01888 |
| 1600 | 0.0405 | 0.0335 | 199.764 | 0.04696 |

### 結果怎麼看

n 每變成 2 倍，時間會變幾倍？

| n 變化 | Add 變幾倍 | Sub 變幾倍 | Mult 變幾倍 | Eval 變幾倍 |
|--------|-----------|-----------|------------|------------|
| 100 → 200 | 約 1.7 倍 | 約 2.2 倍 | 約 3.5 倍 | 約 1.9 倍 |
| 200 → 400 | 約 2.1 倍 | 約 1.6 倍 | 約 4.1 倍 | 約 2.0 倍 |
| 400 → 800 | 約 2.1 倍 | 約 2.1 倍 | 約 3.9 倍 | 約 1.9 倍 |
| 800 → 1600 | 約 2.0 倍 | 約 2.0 倍 | 約 4.3 倍 | 約 2.5 倍 |

- **Add、Sub、Eval**：n 變 2 倍，時間大約變 2 倍 → 符合 **O(n)**（n = m 時，O(n + m) 就是 O(n)）。
- **Mult**：n 變 2 倍，時間大約變 4 倍 → 符合 **O(n²)**。

量測結果跟前面算出來的時間複雜度一致。數字會有一點上下跳動，是因為這些操作都很快，電腦一點小誤差就看得出來。

### 跟上次比

我拿上次陣列版 n = 1600 的數字來比：

| 功能（n = 1600） | 上次（陣列） | 這次（環狀串列） | 大約快幾倍 |
|-----------------|-------------|-----------------|-----------|
| Add | 2.7495 ms | 0.0405 ms | 約 68 倍 |
| Mult | 9214.835 ms | 199.764 ms | 約 46 倍 |
| Eval | 0.05107 ms | 0.04696 ms | 差不多 |

## 申論及開發報告

### 這次學到什麼

1. **同樣的功能，換一種資料結構，速度差很多。** 上次用陣列，每丟一項都要從頭找同指數，`Mult` 是 O(n³)。這次改成「排好序的鏈結串列」，用兩個迭代器一起走就能合併，`Mult` 變成 O(n²)，量測的時間也真的差了幾十倍。
2. **標頭節點和環狀很好用。** 有了標頭節點，空的串列也有一個節點可以指，不用特別去判斷「是不是第一個節點」。而且走訪的結束條件很統一，就是「走回標頭節點」。
3. **可用空間串列是在省時間。** 節點不用的時候不 `delete`，先接到可用空間串列，要用再拿。我又多記了 `tail`，所以 `Clear()` 可以把整串節點一次接過去，只要 O(1)。
4. **template 有一些小規定。** 像 `static` 變數 `spare` 要在 class 外面再寫一次 `ChainNode<T>* Chain<T>::spare = 0;`，還有 `friend` 要搭配「前置宣告」，不然編譯器會不知道 `Polynomial`、`Chain` 是什麼。
5. **把大問題拆成小函式。** 跟上次的 `NewTerm` 一樣，這次把「接一項」交給 `Attach`、「加減共用」交給 `Combine`，其他函式就變得很短。

### 遇到的困難

- `template`、`friend`、前置宣告全部混在一起，後來把它們想成誰需要用誰的資料，就比較好懂。
- 環狀串列最容易搞錯的地方是結束條件，普通的鏈結串列是走到 `NULL` 就停，但環狀串列的最後一個節點是指回標頭節點，如果還用 `!= 0` 來判斷，程式會停不了。
- 乘法的 `ans = ans + temp` 看起來很簡單，但其實每次都會把答案複製一遍，這也是它變成 O(n²) 的原因之一。
- 加減法是靠兩邊都由大到小排好才能合併，所以輸入的時候指數順序一定要對，不然答案就會有問題。

### 還可以更好的地方

1. **輸入時自動排序。** 現在 `operator>>` 假設使用者照指數由大到小輸入。可以把 `Attach` 改成找到對的位置再插進去，這樣亂序輸入也不會錯。
2. **乘法可以更快。** 現在每乘完一項就要複製一次答案，如果改成直接合併，不要複製，或是用分成兩半各自乘再相加的方法，速度還能再提升。
3. **求值可以不用 `pow`。** 可以從高次項往下，用前一項的值再乘x的方式，每一項少算一次次方。
4. **係數改成 `float` 或 `double`。** 現在係數只能是整數，如果要像上次一樣支援 `2.5x²`，要把 `Term` 的 `coef` 改掉。
5. **可用空間串列現在是全部共用的 `static`。** 小程式沒問題，但如果有很多執行緒同時用，就會有問題，要再加保護才可。

### 最後的總結

從第一份作業寫到現在也三份了，資料結構作業難就難在你不僅要寫程式，啊程式通常也難，還要硬搞出報告，每次寫作業都很燒腦，但確實有成長，不可否認。

