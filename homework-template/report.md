# 41143133

作業一

## 解題說明

本題要求依序實作ChainNode、Chain、ChainIterator，再製作使用ChainIterator進行資料處裡的多項式類別，功能包含輸入、輸出、加、減、乘、求值、複製多項式、指派多項式及解構子

### 解題策略

1. 定義結構$$Term$$儲存$$coaf$$及$$exp$$
2. 使用$$ChainNode<T>$$與$$Chain<T>$$建立串列 
3. 實作$$ChainIterator$$並實作$$* -> ++ != ==$$等功能，讓外部走訪多項式時能夠直接透過介面取用
4. 在$$Chain<T>$$中建立指標$$av$$指向回收節點串列，配置節點時優先從$$av$$取得$$GetNode$$刪除時接回$$av$$
5. 使用$$newTerm(a, b)$$在串列中建立新的項式，並通過迴圈找到$$exp$$等於或小於的位置，確保多項式排列，並且使$$exp$$相等之項式直接相加
6. 相加功能鍵利益多項式$$c$$，使用$$newTerm(a, b)$$直接加入兩多項式的每一項後回傳
7. 減法功能建立一多項式$$c$$，將被減式每一項正負反轉儲存後與減式相加
8. 乘法功能使用雙層迭代器走訪兩多項式，將每對項目的係數相乘、指數相加
9. 求值功能走訪每一項進行帶入計算後相加

## 程式實作

以下為主要程式碼：

```cpp
#include <iostream>
#include <cmath>
using namespace std;

struct Term{
    int coef;
    int exp;
};

template<class T> class Chain;
template<class T>
class ChainNode{
    friend class Chain<T>;
private:
    T data;
    ChainNode<T>* link;
};

template<class T>
class Chain{
public:
    class ChainIterator{
    public:
        ChainIterator(ChainNode<T>* startNode=0){
            current=startNode;
        }
        T& operator*() const{return current->data;}
        T* operator->() const{return &current->data;}
        ChainIterator& operator++(){
            current=current->link;
            return *this;
        }
        ChainIterator operator++(int){
            ChainIterator old=*this;
            current=current->link;
            return old;
        }
        bool operator!=(const ChainIterator right) const{
            return current!=right.current;
        }
        bool operator==(const ChainIterator right) const{
            return current==right.current;
        }
        ChainNode<T>* GetNode() const{return current;}
    private:
        ChainNode<T>* current;
    };
	
    typedef ChainIterator iterator;
	
    Chain(){
        head=GetNode();
        head->link=head;
    }
    ~Chain(){
        if(head!=0){
            ChainNode<T>* second=head->link;
            head->link=av;
            av=second;
            head=0;
        }
    }
    void Clear(){
        if(head->link!=head){
            ChainNode<T>* last=head->link;
            while(last->link!=head){
                last=last->link;
            }
            last->link=av;
            av=head->link;
            head->link=head;
        }
    }
    iterator Begin() const{return iterator(head->link);}
    iterator End() const{return iterator(head);}
    void InsertAfter(iterator pos, const T& e){
        ChainNode<T>* p=pos.GetNode();
        ChainNode<T>* node=GetNode();
        node->data=e;
        node->link=p->link;
        p->link=node;
    }
    void DeleteAfter(iterator pos){
        ChainNode<T>* p=pos.GetNode();
        ChainNode<T>* temp=p->link;
        if(temp!=head){
            p->link=temp->link;
            RetNode(temp);
        }
    }
private:
    ChainNode<T>* head;
    static ChainNode<T>* av;

    static ChainNode<T>* GetNode(){
        ChainNode<T>* x;
        if(av!=0){
            x=av;
            av=av->link;
        }else{
            x=new ChainNode<T>;
        }
        return x;
    }
    static void RetNode(ChainNode<T>* x){
        x->link=av;
        av=x;
    }
};

template<class T>
ChainNode<T>* Chain<T>::av=0;





class Polynomial{
public:
    Polynomial();
    Polynomial(const Polynomial& a);
    const Polynomial& operator=(const Polynomial& a);
    ~Polynomial();
    void newTerm(const int c, const int e);
    Polynomial operator+(const Polynomial& b);
    Polynomial operator-(const Polynomial& b);
    Polynomial operator*(const Polynomial& b);
    float Eval(float z);
    friend std::istream& operator>>(std::istream& is, Polynomial& z);
    friend std::ostream& operator<<(std::ostream& os, const Polynomial& z);

private:
    Chain<Term> x;
};

Polynomial::Polynomial(){}

Polynomial::Polynomial(const Polynomial& a){
    Chain<Term>::iterator last=x.End();
    Chain<Term>::iterator xHere=a.x.Begin();
    Chain<Term>::iterator xEnd=a.x.End();
    for(; xHere!=xEnd; ++xHere){
        x.InsertAfter(last, *xHere);
        ++last;
    }
}

Polynomial::~Polynomial(){}

const Polynomial& Polynomial::operator=(const Polynomial& a){
    if(this!=&a){
        x.Clear();
        Chain<Term>::iterator last=x.End();
        Chain<Term>::iterator xHere=a.x.Begin();
        Chain<Term>::iterator xEnd=a.x.End();
        for(; xHere!=xEnd; ++xHere){
            x.InsertAfter(last, *xHere);
            ++last;
        }
    }
    return *this;
}

void Polynomial::newTerm(const int a, const int b){
    if(a==0) return;
    Chain<Term>::iterator n=x.End();
    Chain<Term>::iterator xHere=x.Begin();
    Chain<Term>::iterator xEnd=x.End();
    while(xHere!=xEnd&&xHere->exp>b){
        n=xHere;
        ++xHere;
    }
    if(xHere!=xEnd&&xHere->exp==b){
        xHere->coef+=a;
        if(xHere->coef==0) x.DeleteAfter(n);
    }else{
        Term node;
        node.coef=a;
        node.exp=b;
        x.InsertAfter(n, node);
    }
}

Polynomial Polynomial::operator+(const Polynomial& b){
    Polynomial c;
    Chain<Term>::iterator xHere=x.Begin();
    Chain<Term>::iterator xEnd=x.End();
    for(; xHere!=xEnd; ++xHere){
        c.newTerm(xHere->coef, xHere->exp);
    }
    Chain<Term>::iterator zHere=b.x.Begin();
    Chain<Term>::iterator zEnd=b.x.End();
    for(; zHere!=zEnd; ++zHere){
        c.newTerm(zHere->coef, zHere->exp);
    }
    return c;
}

Polynomial Polynomial::operator-(const Polynomial& b){
    Polynomial c;
    Chain<Term>::iterator xHere=b.x.Begin();
    Chain<Term>::iterator xEnd=b.x.End();
    for(; xHere!=xEnd; ++xHere){
        c.newTerm(-(xHere->coef), xHere->exp);
    }
    return *this+c;
}

Polynomial Polynomial::operator*(const Polynomial& b){
    Polynomial c;
    Chain<Term>::iterator xHere=x.Begin();
    Chain<Term>::iterator xEnd=x.End();
    for(; xHere!=xEnd; ++xHere){
        Chain<Term>::iterator zHere=b.x.Begin();
        Chain<Term>::iterator zEnd=b.x.End();
        for(; zHere!=zEnd; ++zHere){
            c.newTerm(xHere->coef*zHere->coef, xHere->exp+zHere->exp);
        }
    }
    return c;
}

float Polynomial::Eval(float a){
    float z=0;
    Chain<Term>::iterator xHere=x.Begin();
    Chain<Term>::iterator xEnd=x.End();
    for(; xHere!=xEnd; ++xHere){
        z+=xHere->coef*pow(a, xHere->exp);
    }
    return z;
}

istream& operator>>(istream& is, Polynomial& a){
    a.x.Clear();
    int z;
    is >> z;
    for(int i=0; i<z; i++){
        int n, m;
        is >> n >> m;
        a.newTerm(n, m);
    }
    return is;
}

ostream& operator<<(ostream& os, const Polynomial& a){
    bool y=true;
    Chain<Term>::iterator xHere=a.x.Begin();
    Chain<Term>::iterator xEnd=a.x.End();
    for(; xHere!=xEnd; ++xHere){
        if(!y&&xHere->coef>=0) os << "+";
		
        if(xHere->exp==0){
            os << xHere->coef;
        }else{
            if(xHere->coef!=1&&xHere->coef!=-1) os << xHere->coef;
            else if(xHere->coef==-1) os << "-";
			
            switch(xHere->exp){
                case 1:
                    os << "x";
                    break;
                default:
                    os << "x^" << xHere->exp;
                    break;
            }
        }
        y=false;
    }
    if(y) os << "0";
    return os;
}

int main(){
    Polynomial n, m;
    cout << "輸入:項數 係數 指數\n多項式1\n";
    cin >> n;
    cout << "多項式2\n";
    cin >> m;
    cout << "相加=" << n+m << "\t相減=" << n-m << "\t相乘=" << n*m << "\n";
    float a;
    cout << "帶入數";
    cin >> a;
    cout << "項式1值=" << n.Eval(a) << "\n";
	
    Polynomial copyPoly(n);
    Polynomial assignPoly;
    assignPoly=m;
    cout << "複製多項式1=" << copyPoly << "\t" << "指派多項式2=" << assignPoly << "\n";
}
```

## 效能分析
n多項式1的項數、m多項式2的項數
1. 時間複雜度：newTerm $O(n)$ operator+、operator- $O((n+m)^2)$ operator* $O(n^{2}m^2)$ Eval $O(n)$ ~Chain $O(1)$
2. 空間複雜度：空間複雜度為 $O(n+m)$ 乘法結果為 $O(nm)$

## 測試與驗證

### 測試案例

| 測試項目 | 輸入資料 | 預期輸出 | 實際輸出 |
| :--- | :--- | :--- | :--- |
| 多項式 1 輸入 | `3 3 2 2 1 1 0` | $3x^2+2x+1$ | $3x^2+2x+1$ |
| 多項式 2 輸入 | `3 -3 2 1 1 -4 0` | $-3x^2+x-4$ | $-3x^2+x-4$ |
| 多項式相加（含消去項） | $(3x^2+2x+1) + (-3x^2+x-4)$ | `3x-3` | `3x-3` |
| 多項式相減 | $(3x^2+2x+1) - (-3x^2+x-4)$ | `6x^2+x+5` | `6x^2+x+5` |
| 多項式相乘 | $(3x^2+2x+1) \times (-3x^2+x-4)$ | `-9x^4-3x^3-13x^2-7x-4` | `-9x^4-3x^3-13x^2-7x-4` |
| 代入求值（$x=2$） | $3(2)^2 + 2(2) + 1$ | `17` | `17` |
| 零多項式測試 | $(3x^2+2x+1) - (3x^2+2x+1)$ | `0` | `0` |
| 複製建構與指派 | `copyPoly(n)`、`assignPoly=m` | `3x^2+2x+1`、`-3x^2+x-4` | `3x^2+2x+1`、`-3x^2+x-4` |

### 結論

1. 迭代器能夠正常被外部呼叫、使用
2. 程式能正確處理亂序輸入的指數並自動依降冪排列，能夠正常執行加減乘等基礎運算

## 申論及開發報告

### 選擇環狀鏈結串列與可用空間串列的原因

在本程式中，採用環狀鏈結串列搭配$av$指標設計多項式，主要基於以下幾點考量：

1. 迭代器封裝走訪細節
   定義$$ChainIterator$$，提供$$* -> ++ !=$$等運算子，使$$ Polynomial $$類別在進行運算與輸出時不需直接操作底層指標$$ link $$，提高了程式可讀性

3. 多項式在進行加減法與乘法時會產生許多暫時性物件，透過$av$指標管理回收的節點，$$~Chain()$$只需更改兩個指標即可在$O(1)$時間內將整條串列回收
