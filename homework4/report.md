# 41443138
作業四

## 解題說明

### 解題策略
本次作業採用階層式的模板（template）設計，並使用帶有表頭節點（header node）的環狀鏈結串列（Circular Linked List）來表示與運算一元多項式，主要架構由底層至高層分為四個部分：
Term 結構：儲存多項式每一項的資料，包含：
- `coef`：表示多項式的整數係數。
- `exp`：表示多項式的次方（輸入時由大到小排列）。
- `ChainNode<T> 類別`：表示鏈結串列的單一節點，包含資料欄位 data 與指向下一個節點的指標 link。
- `Chain<T> `類別：Chain<T> 使用表頭節點 header 維護環狀串列結構（空串列時 header->link == header），並提供尾端插入（push_back）、清空節點（clearDataNodes）以及取得起點與終點的 Begin()、End() 函式。
- `ChainIterator<T>`:ChainIterator<T> 封裝節點指標走訪邏輯，透過多載 *、->、++、==、!= 運算子，讓外部可以像指標一樣走訪環狀串列。
- `Polynomial<T>`：內部封裝 Chain<Term> 物件 poly 來管理多項式各項，並實作：
- `建構子`：複製建構子（Copy Constructor）、指派運算子（operator=）與解構子（Destructor），確保動態配置的節點能安全複製與釋放。
運算子多載：實作輸入（operator>>）、輸出（operator<<）、加法（operator+）、減法（operator-）、乘法（operator*）與代值計算（Evaluate），並使用 friend 讓輸入與輸出函式能夠

## 程式實作

以下為主要程式碼

```cpp
#include <iostream>
#include <cmath>
using namespace std;

struct Term {
    int coef;
    int exp;

    Term(int c = 0, int e = -1) : coef(c), exp(e) {}
};


template <class T>
class ChainNode {
public:
    T data;
    ChainNode<T>* link;

    ChainNode(const T& d = T(), ChainNode<T>* next = nullptr)
        : data(d), link(next) {}
};


template <class T>
class ChainIterator {
private:
    ChainNode<T>* current;

public:
    typedef ChainIterator<T> iterator;

    ChainIterator(ChainNode<T>* start = nullptr) : current(start) {}

    T& operator*() const { return current->data; }
    T* operator->() const { return &(current->data); }

    iterator& operator++() {
        current = current->link;
        return *this;
    }

    iterator operator++(int) {
        iterator old = *this;
        current = current->link;
        return old;
    }

    bool operator==(const iterator& right) const {
        return current == right.current;
    }

    bool operator!=(const iterator& right) const {
        return current != right.current;
    }
};


template <class T>
class Chain {
protected:
    ChainNode<T>* header;

public:
    typedef ChainIterator<T> iterator;

    Chain() {
        header = new ChainNode<T>(T(), nullptr);
        header->link = header;
    }


    void clearDataNodes() {
        ChainNode<T>* curr = header->link;
        while (curr != header) {
            ChainNode<T>* nextNode = curr->link;
            delete curr;
            curr = nextNode;
        }
        header->link = header;
    }

    ~Chain() {
        clearDataNodes();
        delete header;
        header = nullptr;
    }

    void push_back(const T& d) {
        ChainNode<T>* last = header;
        while (last->link != header) {
            last = last->link;
        }
        last->link = new ChainNode<T>(d, header);
    }

    iterator Begin() const {
        return iterator(header->link);
    }

    iterator End() const {
        return iterator(header);
    }
};


template <class T = Term>
class Polynomial {
private:
    Chain<Term> poly;

public:
    Polynomial() {}

    
    Polynomial(const Polynomial<T>& a) {
        for (Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            poly.push_back(*it);
        }
    }

    
    const Polynomial<T>& operator=(const Polynomial<T>& a) const {
        if (this == &a) return *this;

        Polynomial<T>* self = const_cast<Polynomial<T>*>(this);
        self->poly.clearDataNodes();

        for (Chain<Term>::iterator it = a.poly.Begin(); it != a.poly.End(); ++it) {
            self->poly.push_back(*it);
        }
        return *this;
    }

    
    ~Polynomial() {}

    
    Polynomial<T> operator+(const Polynomial<T>& b) const {
        Polynomial<T> res;
        Chain<Term>::iterator p = poly.Begin();
        Chain<Term>::iterator q = b.poly.Begin();

        while (p != poly.End() && q != b.poly.End()) {
            if (p->exp == q->exp) {
                int sumCoef = p->coef + q->coef;
                if (sumCoef != 0) {
                    res.poly.push_back(Term(sumCoef, p->exp));
                }
                ++p;
                ++q;
            } else if (p->exp > q->exp) {
                res.poly.push_back(*p);
                ++p;
            } else {
                res.poly.push_back(*q);
                ++q;
            }
        }

        while (p != poly.End()) {
            res.poly.push_back(*p);
            ++p;
        }
        while (q != b.poly.End()) {
            res.poly.push_back(*q);
            ++q;
        }
        return res;
    }

    
    Polynomial<T> operator-(const Polynomial<T>& b) const {
        Polynomial<T> res;
        Chain<Term>::iterator p = poly.Begin();
        Chain<Term>::iterator q = b.poly.Begin();

        while (p != poly.End() && q != b.poly.End()) {
            if (p->exp == q->exp) {
                int diffCoef = p->coef - q->coef;
                if (diffCoef != 0) {
                    res.poly.push_back(Term(diffCoef, p->exp));
                }
                ++p;
                ++q;
            } else if (p->exp > q->exp) {
                res.poly.push_back(*p);
                ++p;
            } else {
                res.poly.push_back(Term(-q->coef, q->exp));
                ++q;
            }
        }

        while (p != poly.End()) {
            res.poly.push_back(*p);
            ++p;
        }
        while (q != b.poly.End()) {
            res.poly.push_back(Term(-q->coef, q->exp));
            ++q;
        }
        return res;
    }

    
    Polynomial<T> operator*(const Polynomial<T>& b) const {
        Polynomial<T> total;
        for (Chain<Term>::iterator p = poly.Begin(); p != poly.End(); ++p) {
            Polynomial<T> temp;
            for (Chain<Term>::iterator q = b.poly.Begin(); q != b.poly.End(); ++q) {
                temp.poly.push_back(Term(p->coef * q->coef, p->exp + q->exp));
            }
            total = total + temp;
        }
        return total;
    }

    
    float Evaluate(float x) const {
        double ans = 0.0;
        for (Chain<Term>::iterator it = poly.Begin(); it != poly.End(); ++it) {
            ans += static_cast<double>(it->coef) * pow(static_cast<double>(x), it->exp);
        }
        return static_cast<float>(ans);
    }

    template <class U>
    friend istream& operator>>(istream& is, Polynomial<U>& x);

    template <class U>
    friend ostream& operator<<(ostream& os, const Polynomial<U>& x);
};


template <class T>
istream& operator>>(istream& is, Polynomial<T>& x) {
    x.poly.clearDataNodes();
    int n;
    if (!(is >> n)) return is;

    for (int i = 0; i < n; ++i) {
        int c, e;
        is >> c >> e;
        if (c != 0) {
            x.poly.push_back(Term(c, e));
        }
    }
    return is;
}


template <class T>
ostream& operator<<(ostream& os, const Polynomial<T>& x) {
    int count = 0;
    for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
        count++;
    }

    os << count;
    for (Chain<Term>::iterator it = x.poly.Begin(); it != x.poly.End(); ++it) {
        os << " " << it->coef << " " << it->exp;
    }
    return os;
}

int main() {
    Polynomial<Term> p1, p2;
    float xVal;

    cout << "輸入第一個多項式 (n c1 e1 c2 e2 ...): ";
    cin >> p1;

    cout << "輸入第二個多項式 (n c1 e1 c2 e2 ...): ";
    cin >> p2;

    Polynomial<Term> p3(p1);
    Polynomial<Term> p4;
    p4 = p2;

    cout << "\nP1 = " << p1 << endl;
    cout << "P2 = " << p2 << endl;
    cout << "P3 (複製 P1) = " << p3 << endl;
    cout << "P4 (指派 P2) = " << p4 << endl;

    cout << "\n加法 (P1 + P2) = " << (p1 + p2) << endl;
    cout << "減法 (P1 - P2) = " << (p1 - p2) << endl;
    cout << "乘法 (P1 * P2) = " << (p1 * p2) << endl;

    cout << "\n輸入 x: ";
    cin >> xVal;
    cout << "P1(" << xVal << ") = " << p1.Evaluate(xVal) << endl;

    return 0;
}

```
## 效能分析
１建構子 Polynomial()：建立僅包含一個表頭節點（header）的空環狀串列。
- `時間複雜度`：O(1)
- `空間複雜度`：O(1)

２複製建構子:複製建構子 Polynomial(const Polynomial<T>& a)：透過迭代器走訪來源多項式 a 的 n 個節點並逐一加入新串列（因每次 push_back 從頭找尾端）。
- `時間複雜度`：O(n^2)
- `空間複雜度`：O(n)



３指定運算子 operator=:先清空原本串列的資料節點，再複製來源多項式的所有 n 個節點。
- `時間複雜度`：O(n^2)
- `空間複雜度`：O(n)

４解構子:透過 Chain 解構子走訪並逐一釋放串列中的所有節點與表頭節點。
- `時間複雜度`：O(n)
- `空間複雜度`：O(1)

５加法 operator+ 與減法 operator-：利用雙迭代器同步走訪兩個長度分別為 m與 n 的多項式串列並合併同次方項，結果串列最多有 $m+n$ 項，每次插入至尾端。
- `時間複雜度`：O((m+n)^2)
- `空間複雜度`：O(m+n)

６乘法 operator*：使用雙層迭代器迴圈，將第一個多項式（m 項）的每一項分別乘以第二個多項式（n 項），再累加合併至結果多項式中。
假設兩個多項式分別有 m、n 項：
- `時間複雜度`：O(m^2 n^2)
- `空間複雜度`：O(mn)
７代值計算 Evaluate(float x)：走訪多項式的 n 個節點，使用 pow 計算各項數值並加總。
- `時間複雜度`：O(n)
- `空間複雜度`：O(1)
## 測試與驗證


| 測試案例 | 輸入 | 輸入 | 加法輸出 | 減法輸出  | 乘法輸出 | ｘ輸出 |
| --- | --- | --- | --- | --- | --- | --- |
| 測試一 | `3 3 2 4 1 -2 0` | ` 2 2 1 1 0` | `3 3 2 6 1 -1 0`| `3 3 2 2 1 -3 0`| `3 6 3 11 2 -2 0`|`１８`|
| 測試二 | `3 1 3 -5 2 6 0` | `4 4 4 -2 2 1 1 -7 0` | `5 4 4 1 3 -7 2 1 1 -1 0`| `5 -4 4 1 3 -3 2 -1 1 13 0`| `7 4 7 -20 6 1 5 16 4 13 3 -37 2 6 1 -42 0`|`－６`|
| 測試三 | `3 5 5 3 3 -8 0` | `3 -1 2 10 1 -15 0` | `5 5 5 3 3 -1 2 10 1 -23 0`| `5 5 5 3 3 1 2 -10 1 7 0`|`7 -5 7 50 6 -78 5 -15 3 8 2 -80 1 120 0`| `１７６`|
| 測試四 | `4 7 3 2 2 -9 1 4 0` | `2 1 6 -1 0` | `5 1 6 7 3 2 2 -9 1 3 0`| `5 -1 6 7 3 2 2 -9 1 5 0`|`8 7 9 2 8 -9 7 4 6 -7 3 -2 2 9 1 -4 0`| `５０`|
### 編譯結果
```shell
g++ homework3.cpp -std=c++17 -o homework3.exe
./homework3.exe
```
## 申論及開發報告
為什麼選擇用環狀鏈結串列與迭代器來寫多項式？

這次作業我們照著 ChainNode、Chain、ChainIterator 到 Polynomial 的順序一路搭起來，底層是用有表頭節點（header node）的環狀鏈結串列來存資料，主要原因有三個：

不用擔心陣列容量不夠或搬資料很麻煩
以前用動態陣列寫的時候，都要先開好一塊固定空間，滿了還得重新 new 兩倍大的陣列、把舊資料全部搬過去。改用鏈結串列之後，有多項式新的一項再直接配置一個 ChainNode 接上去就好，而且只存係數不是 0 的項，空間利用上彈性很多。

加了表頭節點（Header Node）跟環狀設計，程式好寫很多
一般的單向鏈結串列在「串列是空的（nullptr）」跟「裡面有資料」的時候，插入或清空常常要分開寫 if 判斷，一不小心指標就會指錯當掉。這次多放一個 header 節點，並讓最後一個節點指回 header 繞成一圈，這樣不管多項式是不是空的，都可以用同一套條件（像是 it != poly.End()）從頭走到尾，寫起來乾淨又不容易出 bug。

把底層指標跟多項式運算分開，邏輯比較清楚
透過 ChainIterator，我們把「怎麼走訪節點」跟「多項式怎麼加減乘」拆開來。寫 Polynomial 的時候不用一直自己去追 ->link 指標，只要像用陣列一樣寫 Begin()、End() 跟 ++it 就能走完整個多項式，整個程式的架構看起來清楚很多，之後要檢查或修改也比較方便。
