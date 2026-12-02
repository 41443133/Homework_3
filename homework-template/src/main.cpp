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
