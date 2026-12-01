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
        result = result + temp;   //加進答案，相同指數會自動合併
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