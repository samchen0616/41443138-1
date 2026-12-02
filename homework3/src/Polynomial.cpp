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
