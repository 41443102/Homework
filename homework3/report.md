41443102
作業三：多項式 Polynomial（環狀鏈結串列版）
題目：多項式（Polynomial）
解題說明
這次要寫一個 Polynomial 多項式類別，資料不是用上次的陣列，而是要用「含標頭節點的環狀鏈結串列」來存。題目要我們寫出下面九個功能，並且測試：
代號
功能
我寫的函式
(a)
輸入
operator>>
(b)
輸出
operator<<
(c)
複製建構子
Polynomial(const Polynomial& a)
(d)
指定運算子
operator=
(e)
解構子（把節點還給可用空間串列）
~Polynomial()
(f)
加法
operator+
(g)
減法
operator-
(h)
乘法
operator*
(i)
代入求值
Evaluate
另外老師要我們「依序實作」五個東西：
1.  ChainNode（節點，template）
2.  Chain（環狀串列，template）
3.  ChainIterator（迭代器，template）
4.  Polynomial（多項式）
5.  Available Lists（可用空間串列，加分項）
這五個我全部都有做。
我的想法（How to do?）
① 多項式要拆成「一項一項」。 多項式 3x² + 2x 可以拆成 3x² 和 2x，每一項要記兩個數字：係數和指數。所以我先寫一個 Term，裡面放 coef（係數）和 exp（指數）。
② 用「火車」的方式把每一項串起來。 鏈結串列就像一列火車：
• 一節車廂叫一個「節點」（ChainNode），裡面裝一項 Term，還有一條 link 連到下一節車廂。
• 整列火車叫 Chain。
• 「環狀」的意思是最後一節車廂會再連回車頭，變成一個圓圈。
• 「標頭節點」就是那個車頭。車頭自己不裝資料，只是當記號，所以走一圈回到車頭，就表示走完了。
空的：    head ─┐
           ↑────┘                  （車頭指回自己）

有資料：  head → [3|2] → [2|1] ─┐
           ↑────────────────────┘   （最後一節指回車頭）
③ 迭代器像一根「手指」。 ChainIterator 是用來走訪串列的。手指指到哪一節，*it 就是那一節的資料，++it 就是手指移到下一節。Begin() 是第一個有資料的車廂，End() 是車頭。
④ 加分項：可用空間串列（備用箱）。 不用的節點如果直接 delete，之後要用又得再 new，很浪費時間。所以老師教我們把用不到的節點先放進一個「備用箱」（我取名叫 spare），要新節點時先去備用箱拿，沒有才 new。題目 (e) 說解構子要「把所有節點還給可用空間串列」，就是這個意思。因為我有另外記住最後一節車廂（tail），所以 Clear() 可以把整串車廂一次放進備用箱，不用一個一個放。
⑤ 因為指數由大排到小，所以加減法比上次簡單。 上次用陣列，每丟一項進去都要從頭找有沒有同指數。這次兩個多項式都已經排好了，只要像「合併兩排已經排好的隊伍」一樣，兩邊各放一根手指，每次比較指數，一次走完就結束了。
• 加法和減法：共用同一個函式 Combine，sign 是 1 就是加，是 -1 就是減。
• 乘法：就是國中學的分配律，A 的每一項去乘整個 B，得到一個暫時的多項式，再加進答案裡。
• 求值：每一項算「係數 × x 的指數次方」，全部加起來。
• 係數是 0 的項不存：Attach 會把它擋掉，所以 A - A 會是空的串列，印出來就是 0。
舉例說明
假設 a = 3x² + 2x，b = x + 5。
加法（兩根手指一起走）：
pa 指 3x²，pb 指 x   → 指數 2 > 1，先放 3x²，pa 往後
pa 指 2x， pb 指 x   → 指數一樣，2 + 1 = 3，放 3x，兩根手指都往後
pa 走完了，pb 指 5   → 把剩下的 5 搬過來
答案：3x² + 3x + 5
減法：走法一樣，只是遇到 b 的項要把係數變成負的。答案：3x² + x - 5。
乘法：
a 的 3x² × (x + 5) = 3x³ + 15x²     → 答案先變成 3x³ + 15x²
a 的 2x  × (x + 5) = 2x² + 10x      → 加進答案，15x² + 2x² = 17x²
答案：3x³ + 17x² + 10x
求值：把 x = 2 代進 a：3×2² + 2×2 = 12 + 4 = 16。
輸入格式
先輸入有幾項，再輸入每一項的「係數 指數」，指數要由大到小。例如 3x¹⁴ + 2x⁸ + 1 要輸入：
3 3 14 2 8 1 0
第一個 3 是「共有 3 項」，後面是三組（係數 指數）：3 14、2 8、1 0。
程式實作
程式碼
#include <iostream>
#include <cmath>     // 為了使用 pow() 算次方
using namespace std;

// 先跟編譯器說：「後面會有這兩個 class」，因為它們會互相用到
template <class T> class Chain;
template <class T> class ChainIterator;

// Term = 多項式的「一項」
// 例如 3x^14 → coef(係數)=3, exp(指數)=14
struct Term {
    int coef;    // 係數
    int exp;     // 指數
    Term(int c = 0, int e = 0) {   // 建立一項時，順便設定係數和指數
        coef = c;
        exp = e;
    }
};

// ChainNode = 串列裡的一個「節點」(想成一節火車車廂)
// data = 這節車廂裝的資料 (這裡裝一項 Term)
// link = 一條線，指向下一節車廂
template <class T>
class ChainNode {
    friend class Chain<T>;          // 允許 Chain 直接用 data 和 link
    friend class ChainIterator<T>;  // 允許迭代器也用
public:
    ChainNode() { link = 0; }       // 剛建立時，還沒接到任何車廂 (0 = 空)
private:
    T data;                // 車廂裡的資料
    ChainNode<T>* link;    // 指向下一節車廂
};

// ChainIterator = 迭代器 (想成一根「手指」)
//   *it  → 看手指指的那節裡面裝什麼
//   ++it → 手指移到下一節
template <class T>
class ChainIterator {
public:
    ChainIterator(ChainNode<T>* start = 0) { cur = start; }

    T& operator*() const { return cur->data; }          // 看目前這一節的資料
    T* operator->() const { return &(cur->data); }      // 讓我們可以寫 it->exp

    ChainIterator& operator++() {                       // ++it：手指往下一節
        cur = cur->link;
        return *this;
    }
    ChainIterator operator++(int) {                     // it++：功能一樣
        ChainIterator old = *this;
        cur = cur->link;
        return old;
    }
    bool operator!=(const ChainIterator& other) const { return cur != other.cur; }
    bool operator==(const ChainIterator& other) const { return cur == other.cur; }
private:
    ChainNode<T>* cur;   // 手指目前指的節點 (cur = current)
};

// Chain = 環狀串列 (有一個「標頭節點」head，也就是車頭)
// 「走一圈回到車頭」就代表走完了。
// 【加分項：備用節點串列 spare】
// 不用的節點不 delete，而是放進 spare 這個「備用箱」。
// 需要新節點，先從備用箱拿，沒有才 new 一個新的。
template <class T>
class Chain {
public:
    typedef ChainIterator<T> iterator;   // 取個短名字

    Chain() {                  // 建立空串列：只有車頭，車頭指回自己
        head = GetNode();
        head->link = head;
        tail = head;
    }

    Chain(const Chain& other) {    // 複製：先做空的，再把對方每一項複製進來
        head = GetNode();
        head->link = head;
        tail = head;
        for (iterator it = other.Begin(); it != other.End(); ++it)
            InsertBack(*it);
    }

    Chain& operator=(const Chain& other) {   // 指定 (a = b)
        if (this != &other) {      // 自己指定給自己就什麼都不用做
            Clear();
            for (iterator it = other.Begin(); it != other.End(); ++it)
                InsertBack(*it);
        }
        return *this;
    }

    ~Chain() {                 // 串列消失時：全部節點(含車頭)都放回備用箱
        Clear();
        RetNode(head);
    }

    iterator Begin() const { return iterator(head->link); }   // 第一個有資料的車廂
    iterator End() const { return iterator(head); }           // 車頭 = 走完一圈

    void InsertBack(const T& x) {     // 在最後面加一節新車廂
        ChainNode<T>* node = GetNode();   // 拿一個節點
        node->data = x;                   // 放進資料
        node->link = head;                // 新車廂是最後一節，要指回車頭
        tail->link = node;                // 原本的最後一節，改接到新車廂
        tail = node;                      // 記住新的最後一節
    }

    void Clear() {                    // 清空：整串一次放進備用箱，很快
        if (head->link != head) {     // 不是空的才需要處理
            tail->link = spare;       // 這串的尾巴，接到備用箱原本的內容
            spare = head->link;       // 備用箱改從這串的第一節開始
            head->link = head;        // 車頭恢復成「空的」
            tail = head;
        }
    }

    static void FreeAvailable() {     // 程式結束前，把備用箱的節點真的刪掉
        while (spare != 0) {
            ChainNode<T>* temp = spare;
            spare = spare->link;
            delete temp;
        }
    }

private:
    ChainNode<T>* head;          // 車頭
    ChainNode<T>* tail;          // 最後一節車廂
    static ChainNode<T>* spare;  // 備用箱 (所有 Chain 共用同一個)

    static ChainNode<T>* GetNode() {  // 要一個節點：備用箱有就拿，沒有才 new
        ChainNode<T>* node;
        if (spare != 0) {
            node = spare;
            spare = spare->link;
        } else {
            node = new ChainNode<T>;
        }
        node->link = 0;
        return node;
    }
    static void RetNode(ChainNode<T>* node) {   // 還一個節點到備用箱最前面
        node->link = spare;
        spare = node;
    }
};

// static 變數要在 class 外面「再宣告一次」並給初始值
template <class T>
ChainNode<T>* Chain<T>::spare = 0;

// Polynomial = 多項式，裡面用一條 Chain 存每一項 (指數由大到小)
class Polynomial {
    friend istream& operator>>(istream& is, Polynomial& x);
    friend ostream& operator<<(ostream& os, const Polynomial& x);
public:
    Polynomial() {}                                    // 空的多項式 (就是 0)
    Polynomial(const Polynomial& a);                   // (c) 複製
    const Polynomial& operator=(const Polynomial& a);  // (d) 指定
    ~Polynomial();                                     // (e) 消失時回收節點

    Polynomial operator+(const Polynomial& b) const;   // (f) 加
    Polynomial operator-(const Polynomial& b) const;   // (g) 減
    Polynomial operator*(const Polynomial& b) const;   // (h) 乘
    float Evaluate(float x) const;                     // (i) 代入 x 算答案

private:
    Chain<Term> poly;   // 存放所有項

    void Attach(int c, int e) {            // 在最後面加一項，係數 0 的項不加
        if (c != 0) poly.InsertBack(Term(c, e));
    }
    Polynomial Combine(const Polynomial& b, int sign) const;   // 加減共用
};

Polynomial::Polynomial(const Polynomial& a) : poly(a.poly) {}

const Polynomial& Polynomial::operator=(const Polynomial& a) {
    if (this != &a) poly = a.poly;
    return *this;   // 回傳自己，這樣才能寫 x = y = z
}

Polynomial::~Polynomial() {
    poly.Clear();   // 把節點全放回備用箱
}

// (a) 輸入：先讀項數 n，再讀 n 組「係數 指數」
istream& operator>>(istream& is, Polynomial& x) {
    int n;       // 共幾項
    int c, e;    // c = 係數, e = 指數
    is >> n;
    x.poly.Clear();              // 先清掉舊的內容
    for (int i = 0; i < n; i++) {
        is >> c >> e;
        x.Attach(c, e);          // 一項一項加到串列後面
    }
    return is;
}

// (b) 輸出：印成 3x^14 + 2x^8 - x + 1 這種樣子
ostream& operator<<(ostream& os, const Polynomial& x) {
    Chain<Term>::iterator it = x.poly.Begin();   // 手指放在第一項
    if (it == x.poly.End()) {    // 一項都沒有，就是 0
        os << "0";
        return os;
    }
    bool isFirst = true;   // 現在是不是第一項？(第一項前面不用印 + )
    for (; it != x.poly.End(); ++it) {
        int c = it->coef;   // 這一項的係數
        int e = it->exp;    // 這一項的指數

        // 步驟1：印符號
        if (isFirst) {
            if (c < 0) os << "-";
        } else {
            if (c < 0) os << " - ";
            else       os << " + ";
        }
        // 步驟2：印係數 (負號印過了，所以用絕對值；係數 1 又有 x 就不印 1)
        int absC = (c < 0) ? -c : c;
        if (absC != 1 || e == 0) os << absC;
        // 步驟3：印 x 和指數 (指數 1 只印 x，指數 0 不印 x)
        if (e >= 1) os << "x";
        if (e > 1)  os << "^" << e;

        isFirst = false;
    }
    return os;
}

// 加減法共用：像「合併兩排已排好的隊伍」，兩邊各放一根手指 (pa, pb)
//   一樣大 → 係數相加(減)，兩根手指都往後
//   a 的大 → 先放 a 這項，a 的手指往後
//   b 的大 → 先放 b 這項，b 的手指往後
Polynomial Polynomial::Combine(const Polynomial& b, int sign) const {
    Polynomial result;   // 存答案
    Chain<Term>::iterator pa = poly.Begin(),   endA = poly.End();
    Chain<Term>::iterator pb = b.poly.Begin(), endB = b.poly.End();

    while (pa != endA && pb != endB) {
        if (pa->exp == pb->exp) {
            result.Attach(pa->coef + sign * pb->coef, pa->exp);
            ++pa;
            ++pb;
        } else if (pa->exp > pb->exp) {
            result.Attach(pa->coef, pa->exp);
            ++pa;
        } else {
            result.Attach(sign * pb->coef, pb->exp);
            ++pb;
        }
    }
    // 其中一邊先走完，另一邊剩下的全部直接搬過來
    for (; pa != endA; ++pa) result.Attach(pa->coef, pa->exp);
    for (; pb != endB; ++pb) result.Attach(sign * pb->coef, pb->exp);
    return result;
}

// (f) 加法
Polynomial Polynomial::operator+(const Polynomial& b) const {
    return Combine(b, 1);
}
// (g) 減法
Polynomial Polynomial::operator-(const Polynomial& b) const {
    return Combine(b, -1);
}

// (h) 乘法：a 的「每一項」都去乘 b 的「每一項」，最後全部加起來
Polynomial Polynomial::operator*(const Polynomial& b) const {
    Polynomial result;   // 一開始是 0
    for (Chain<Term>::iterator pa = poly.Begin(); pa != poly.End(); ++pa) {
        Polynomial temp;   // 暫存：a 的這一項 乘以 整個 b
        for (Chain<Term>::iterator pb = b.poly.Begin(); pb != b.poly.End(); ++pb) {
            // 係數相乘，指數相加 (例如 3x^2 * 2x^5 = 6x^7)
            temp.Attach(pa->coef * pb->coef, pa->exp + pb->exp);
        }
        result = result + temp;   // 加進答案 (相同指數會自動合併)
    }
    return result;
}

// (i) 代入 x 算答案：每一項算 係數 × x的指數次方，再全部加起來
float Polynomial::Evaluate(float x) const {
    float sum = 0;
    for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
        sum = sum + it->coef * pow(x, it->exp);
    }
    return sum;
}

int main() {
    {   // 大括號：讓 a、b 等變數先消失(回收節點)，再做最後清理
        Polynomial a, b;

        cout << "請輸入多項式 A (例如: 3 3 14 2 8 1 0): ";
        cin >> a;
        cout << "請輸入多項式 B: ";
        cin >> b;

        cout << "\nA(x) = " << a << endl;
        cout << "B(x) = " << b << endl;

        cout << "A + B = " << (a + b) << endl;
        cout << "A - B = " << (a - b) << endl;
        cout << "A * B = " << (a * b) << endl;

        Polynomial c(a);   // 測試複製
        Polynomial d;
        d = b;             // 測試指定
        cout << "\n複製 A 得到 C(x) = " << c << endl;
        cout << "指定 B 得到 D(x) = " << d << endl;

        float x;
        cout << "\n請輸入 x 的值,計算 A(x): ";
        cin >> x;
        cout << "A(" << x << ") = " << a.Evaluate(x) << endl;
    }
    Chain<Term>::FreeAvailable();   // 把備用箱裡的節點真正刪掉
    return 0;
}
一些重點
• Chain 只有標頭節點時就是空的。 空串列不是指向 NULL，而是車頭指回自己。所以走訪時「結束的條件」是走回車頭（it != End()），不是 it != 0。
• 為什麼要寫 friend： ChainNode 的 data 和 link 是私有的，要讓 Chain 和 ChainIterator 能用，就要在 ChainNode 裡寫 friend。operator>> 和 operator<< 不是 Polynomial 的成員函式，所以也要在 Polynomial 裡寫 friend，它們才碰得到 poly。
• 為什麼 Polynomial 的複製建構子很短： 因為真正在管節點的是 Chain，我已經在 Chain 裡寫好複製建構子和 operator=，Polynomial 只要呼叫它們就好。這樣不會變成兩個多項式共用同一串節點。
• template 的 static 變數要在 class 外面再寫一次： spare 是 static，所有 Chain<Term> 共用同一個備用箱，初始值要在 class 外面寫 ChainNode<T>* Chain<T>::spare = 0;，沒寫的話編譯不會過。
• main 裡多一層大括號： 是為了讓 a、b 這些多項式先消失（把節點放回備用箱），最後再用 FreeAvailable() 把備用箱裡的節點真的 delete 掉，這樣才不會有記憶體洩漏。
效能分析
下面的 n 是第一個多項式的項數，m 是第二個多項式的項數。
時間複雜度
功能
時間複雜度
白話原因
InsertBack（接在最後面）
O(1)
有記住最後一節 tail，直接接上去，不用從頭找
GetNode、RetNode
O(1)
從備用箱拿一個，或放一個進去，都只動最前面
Clear（清空）
O(1)
整串車廂一次接到備用箱，不用一個一個放
複製建構子、operator=
O(n)
每一項複製一次
輸入 >>
O(k)，k 是輸入的項數
每輸入一項就接在最後面，接一次是 O(1)
輸出 <<
O(n)
每一項印一次
加法 +、減法 -
O(n + m)
兩根手指各走一遍，誰也不會走回頭路
乘法 *
O(n × (n + m))，n = m 時是 O(n²)
A 每一項（n 次）都要做一個暫時多項式 O(m)，再加進答案 O(答案長度 + m)，答案最多 n+m−1 項
Evaluate（求值）
O(n)
每一項算一次（把 pow 當成一步）
空間複雜度
功能
空間複雜度
白話原因
一個多項式
O(n)
n 項就要 n 個節點（另外多一個車頭）
加法、減法
O(n + m)
答案最多 n+m 項
乘法
O(n + m)
答案最多 n+m−1 項，過程中的暫時多項式最多 m 項
Evaluate
O(1)
只用一個變數 sum
備用箱 spare
最多是用過的節點數
回收的節點先放著等下次用，程式結束前用 FreeAvailable() 真的刪掉
這次 +、-、* 的參數都是 const Polynomial&（傳參考），不會像上次一樣每次呼叫都多複製一份對方，所以不會多花 O(m) 的空間。
跟上次（陣列版）比一比
功能
上次（陣列）
這次（環狀串列）
為什麼變快
加法
O(n²)
O(n + m)
上次每丟一項都要從頭找同指數；這次兩邊都排好了，一次走完
乘法
O(n³)
O(n²)
同上，少了「從頭找」那一層
輸入
O(k²)
O(k)
上次每項都要檢查有沒有同指數；這次直接接在最後面
求值
O(n)
O(n)
一樣，每一項都要算
測試與驗證
測試案例
下面「實際結果」是我真的把程式跑出來的結果，每一個都有用手算對過。
測試
輸入 a
輸入 b
A + B
A − B
A × B
1 老師題目的格式
3x¹⁴+2x⁸+1
8x¹⁴−3x¹⁰+10x⁶
11x^14 - 3x^10 + 2x^8 + 10x^6 + 1
-5x^14 + 3x^10 + 2x^8 - 10x^6 + 1
24x^28 - 9x^24 + 16x^22 + 30x^20 - 6x^18 + 28x^14 - 3x^10 + 10x^6
2 一般情況
3x²+2x
x+5
3x^2 + 3x + 5
3x^2 + x - 5
3x^3 + 17x^2 + 10x
3 完全相消
3x²+2x
−3x²−2x
0
6x^2 + 4x
-9x^4 - 12x^3 - 4x^2
4 其中一個是 0（0 項）
0
x+5
x + 5
-x - 5
0
5 兩數和差
x+1
x−1
2x
2
x^2 - 1
6 係數 1、−1 和常數
x³−x+4
1
x^3 - x + 5
x^3 - x + 3
x^3 - x + 4
7 五項乘一項
x⁴+x³+x²+x+1
x
x^4 + x^3 + x^2 + 2x + 1
x^4 + x^3 + x^2 + 1
x^5 + x^4 + x^3 + x^2 + x
• 測試 3 是為了確認「相加變成 0 的項」不會留在串列裡，結果印出 0，沒有多餘的 0x^2。
• 測試 4 是為了確認空的多項式也能正常加減乘。
• 測試 5 的 x^2 - 1，中間的 x 有消掉，代表同指數合併是對的。
• 測試 6 是為了確認輸出時，係數 1 不會印成 1x，負的係數會印成 - 而不是 + -。
執行範例（測試 1）
編譯與執行：
$ g++ -std=c++11 -o polynomial polynomial_easy.cpp
$ ./polynomial
輸入：
3 3 14 2 8 1 0
3 8 14 -3 10 10 6
2
輸出：
A(x) = 3x^14 + 2x^8 + 1
B(x) = 8x^14 - 3x^10 + 10x^6
A + B = 11x^14 - 3x^10 + 2x^8 + 10x^6 + 1
A - B = -5x^14 + 3x^10 + 2x^8 - 10x^6 + 1
A * B = 24x^28 - 9x^24 + 16x^22 + 30x^20 - 6x^18 + 28x^14 - 3x^10 + 10x^6

複製 A 得到 C(x) = 3x^14 + 2x^8 + 1
指定 B 得到 D(x) = 8x^14 - 3x^10 + 10x^6

A(2) = 49665
手算驗證
• 求值：3×2¹⁴ + 2×2⁸ + 1 = 3×16384 + 2×256 + 1 = 49152 + 512 + 1 = 49665，跟程式一樣。
• 加法：x¹⁴ 是 3+8=11，x¹⁰ 只有 b 有，是 −3，x⁸ 只有 a 有，是 2，x⁶ 只有 b 有，是 10，最後的常數是 1。
• 有一個很好用的檢查方法：把 x = 1 代進去。 因為 1 的幾次方都是 1，所以「所有係數加起來」就是 x = 1 的答案。
    ◦ A(1) = 3+2+1 = 6，B(1) = 8−3+10 = 15
    ◦ 加法：11−3+2+10+1 = 21 = 6+15 ✔
    ◦ 減法：−5+3+2−10+1 = −9 = 6−15 ✔
    ◦ 乘法：24−9+16+30−6+28−3+10 = 90 = 6×15 ✔
• 乘法的頭尾：最前面是 3x¹⁴ × 8x¹⁴ = 24x²⁸，最後面是 1 × 10x⁶ = 10x⁶，也都對。
小結論
• 加、減、乘的結果跟手算一致，連 x = 1 的檢查也全部通過。
• 係數變 0 的項不會被存起來，空的多項式會印成 0，沒有當掉。
• 輸出的格式有把 1x、+ - 這種怪樣子處理掉，看起來比上次舒服多了。
效能量測
怎麼量
用 <chrono> 計時。每次做兩個 n 項的多項式（1 + x + x² + ... + x^(n-1)）。因為 Add、Sub、Evaluate 太快了，一次量不準，所以我每種都重複做 200 次再取平均，這樣重複量 5 輪，最後再平均一次；Mult 比較慢，每輪做一次。
把 main 換成下面這段就可以量（前面要加 #include <chrono>、#include <sstream>、#include <cstdio>）：
#include <chrono>
#include <sstream>
#include <cstdio>

// 做一個 1 + x + x^2 + ... + x^(n-1) 的多項式 (指數由大到小輸入)
Polynomial make(int n) {
    ostringstream s;
    s << n;
    for (int i = n - 1; i >= 0; i--) s << " 1 " << i;
    istringstream in(s.str());
    Polynomial p;
    in >> p;
    return p;
}

int main() {
    using namespace std::chrono;
    int sizes[] = {100, 200, 400, 800, 1600};
    for (int n : sizes) {
        Polynomial a = make(n), b = make(n);
        const int R = 5;
        double tadd = 0, tsub = 0, tmul = 0, teval = 0;
        volatile float sink = 0;
        for (int r = 0; r < R; r++) {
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
量測結果
（編譯方式：g++ -std=c++17 -O0，單位是毫秒 ms）
n（項數）
Add
Sub
Mult
Eval
100
0.0023
0.0019
0.697
0.00240
200
0.0043
0.0032
2.769
0.00589
400
0.0085
0.0067
10.717
0.00950
800
0.0170
0.0136
43.181
0.02134
1600
0.0347
0.0269
168.100
0.03972
結果怎麼看
n 每變成 2 倍，時間會變幾倍？
n 變化
Add 變幾倍
Sub 變幾倍
Mult 變幾倍
Eval 變幾倍
100 → 200
約 1.9 倍
約 1.7 倍
約 4.0 倍
約 2.5 倍
200 → 400
約 2.0 倍
約 2.1 倍
約 3.9 倍
約 1.6 倍
400 → 800
約 2.0 倍
約 2.0 倍
約 4.0 倍
約 2.3 倍
800 → 1600
約 2.0 倍
約 2.0 倍
約 3.9 倍
約 1.9 倍
• Add、Sub、Eval：n 變 2 倍，時間大約變 2 倍 → 符合 O(n)（n = m 時 O(n + m) 就是 O(n)）。Eval 的倍數跳來跳去，是因為它太快了，電腦的一點小誤差就會看得出來。
• Mult：n 變 2 倍，時間大約變 4 倍 → 符合 O(n²)。
量測結果跟前面算出來的時間複雜度一致。
跟上次比
我拿上次陣列版 n = 1600 的數字來比：
功能（n = 1600）
上次（陣列）
這次（環狀串列）
大約快幾倍
Add
2.7495 ms
0.0347 ms
約 79 倍
Mult
9214.835 ms
168.100 ms
約 55 倍
Eval
0.05107 ms
0.03972 ms
差不多
要注意，兩次不是在同一台電腦、同一個時間量的，所以倍數只能當參考。但「Mult 從快 10 秒變成不到 0.2 秒」這個差距，已經大到不是電腦不同造成的。Eval 兩次做的事一樣，所以時間也差不多。
申論及開發報告
這次學到什麼
1.  同樣的功能，換一種資料結構，速度差很多。 上次用陣列，每丟一項都要從頭找同指數，Mult 是 O(n³)。這次改成「排好序的鏈結串列」，兩根手指一起走就能合併，Mult 變成 O(n²)，量測的時間也真的差了五十幾倍。
2.  標頭節點和環狀很好用。 有了車頭，空的串列也有一個節點可以指，不用特別去判斷「是不是第一個節點」。而且走訪的結束條件很統一，就是「走回車頭」。
3.  可用空間串列是在省時間。 節點不用的時候不 delete，先放進備用箱，要用再拿。我又多記了 tail，所以 Clear() 可以把整串節點一次放進去，只要 O(1)。
4.  template 有一些小規定。 像 static 變數 spare 要在 class 外面再寫一次 ChainNode<T>* Chain<T>::spare = 0;，還有 friend 要搭配「前置宣告」，不然編譯器會不知道 Chain 是什麼。
5.  把大問題拆成小函式。 跟上次的 NewTerm 一樣，這次把「接一項」交給 Attach、「加減共用」交給 Combine，其他函式就變得很短。
遇到的困難
• template、friend、前置宣告全部混在一起，剛看到的時候真的會頭暈。後來把它們想成「誰需要用誰的資料」，就比較好懂：節點的資料是私有的，所以要讓 Chain 和迭代器當朋友。
• 環狀串列最容易搞錯的地方是結束條件。普通的鏈結串列是走到 NULL 就停，但環狀串列的最後一節是指回車頭，如果還用 != 0 來判斷，程式會永遠轉不停。
• 乘法的 result = result + temp 看起來很簡單，但其實每次都會把答案複製一遍，這是它變成 O(n²) 的原因之一，當初寫的時候沒有想到。
• 加減法是靠「兩邊都由大到小排好」才能這樣合併，所以輸入的時候指數順序一定要對，不然答案會錯。
還可以更好的地方
1.  輸入時自動排序。 現在 operator>> 假設使用者照指數由大到小輸入。可以把 Attach 改成「找到對的位置再插進去」，這樣亂序輸入也不會錯。
2.  乘法可以更快。 現在每乘完一項就要複製一次答案。如果改成直接合併，不要複製，或是用「分成兩半各自乘再相加」的方法，速度還能再提升。
3.  求值可以不用 pow。 可以從高次項往下，用「前一項的值再乘 x」的方式（類似秦九韶／Horner 的方法），每一項少算一次次方。
4.  係數改成 float 或 double。 現在係數只能是整數，如果要像上次一樣支援 2.5x²，要把 Term 的 coef 改掉。
5.  備用箱現在是全部共用的 static。 小程式沒問題，但如果有很多執行緒同時用，就會有問題，要再加保護才行。
最後的總結
這次的作業比上次難不少，光是弄清楚 ChainNode、Chain、ChainIterator、Polynomial 四個東西誰管誰，就花了不少時間。不過把它想成「火車、車頭、手指、備用箱」之後，就沒有那麼可怕了。做完之後拿來跟上次的陣列版比較，看到 Mult 從十秒變成不到零點二秒，真的有感覺到「資料結構選對了，程式差這麼多」。雖然過程中卡關的時間比較多，但最後每個測試都跟手算一樣，還是滿有成就感的。
