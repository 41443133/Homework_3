#include <iostream>
#include <cmath>
using namespace std;
class Polynomial;
class Term{
    friend Polynomial;
    friend std::ostream& operator<<(std::ostream& os, const Polynomial& x);
    friend std::istream& operator>>(std::istream& is, Polynomial& x);
private:
    int coef;
    int exp;
    Term* link;
};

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
    float Eval(float x);
    friend std::istream& operator>>(std::istream& is, Polynomial& x);
    friend std::ostream& operator<<(std::ostream& os, const Polynomial& x);

private:
    Term* head;
};

Polynomial::Polynomial(){
	head=new Term;
    head->link=head;
}

Polynomial::Polynomial(const Polynomial& a){
    head=new Term;
    head->link=head;
    Term* last=head;
    for(Term* i=a.head->link; i!=a.head; i=i->link){
        Term* node=new Term;
        node->coef=i->coef;
        node->exp=i->exp;
        node->link=head;
        last->link=node;
        last=node;
    }
}

Polynomial::~Polynomial(){
    if(head!=0){
        Term* n=head->link;
        while(n!=head){
            Term* m=n;
            n=n->link;
            delete m;
        }
        delete head;
    }
}

const Polynomial& Polynomial::operator=(const Polynomial& a) {
    if(this!=&a){
        Term* n=head->link;
        while(n!=head){
            Term* temp=n;
            n=n->link;
            delete temp;
        }
        head->link=head;

        Term* last=head;
        for(Term* n=a.head->link; n!=a.head; n=n->link){
            Term* node=new Term;
            node->coef=n->coef;
            node->exp=n->exp;
            node->link=head;
            last->link=node;
            last=node;
        }
    }
    return *this;
}

void Polynomial::newTerm(const int a, const int b){
	if(a==0) return;
	Term* n=head;
	Term* m=head->link;
    while(m!=head&&m->exp>b){
        n=m;
        m=m->link;
    }
    if(m!=head&&m->exp==b){
        m->coef+=a;
    }else{
        Term* node=new Term;
        node->coef=a;
        node->exp=b;
        node->link=m;
        n->link=node;
    }
}

Polynomial Polynomial::operator+(const Polynomial& b){
    Polynomial c;
    for(Term* p=head->link; p!=head; p=p->link){
        c.newTerm(p->coef, p->exp);
    }
    for(Term* q=b.head->link; q!=b.head; q=q->link){
        c.newTerm(q->coef, q->exp);
    }
    return c;
}

Polynomial Polynomial::operator-(const Polynomial& b){
    Polynomial c;
    for(Term* i=b.head->link; i!=b.head; i=i->link){
        c.newTerm(-(i->coef),i->exp);
    }
    return *this+c;
}

Polynomial Polynomial::operator*(const Polynomial& b){
    Polynomial c;
    for(Term* i=head->link; i!=head; i=i->link){
        for(Term* j=b.head->link; j!=b.head; j=j->link){
            c.newTerm(i->coef*j->coef, i->exp+j->exp);
        }
    }
    return c;
}

float Polynomial::Eval(float a){
    float x=0;
    for(Term* i=head->link; i!=head; i=i->link){
        x+=i->coef*pow(a,i->exp);
    }
    return x;
}


istream& operator>>(istream& is, Polynomial& a){
    a.head->link = a.head;
    int x;
    is >> x;
    for(int i=0; i<x; i++){
        int n, m;
        is >> n >> m;
        a.newTerm(n, m);
    }
    return is;
}

ostream& operator<<(ostream& os, const Polynomial& a){
    bool z=true;
    for(Term* i=a.head->link; i!=a.head; i=i->link){
        if(!z&&i->coef>=0) os << "+";
	        if(i->exp==0){
       		    os << i->coef;
        	}else{
            	if(i->coef!=1&&i->coef!=-1) os << i->coef;
            else if(i->coef==-1) os << "-";
            switch(i->exp){
                case 1:
                    os << "x";
                    break;
                default:
                    os << "x^" << i->exp;
                    break;
            }
        }
        z=false;
    }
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
    assignPoly = m;
    cout << "複製多項式1 = " << copyPoly << "\t" << "指派多項式2 = " << assignPoly << "\n";
}
