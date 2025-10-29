#include <bits/stdc++.h>
using namespace std;
typedef vector<int>::iterator vit;
//定义分数类，在c里面可以写结构体是一样的
class Fraction {
public:
    int numerator;
    int denominator;
    Fraction(int a = 0, int b = 1) : numerator(a), denominator(b) {
        simplify();
    }

    //定义分数的四则运算符
    Fraction operator+ (const Fraction& rhs) const {
        Fraction result;
        result.numerator = this->numerator * rhs.denominator + rhs.numerator * this->denominator;
        result.denominator = this->denominator * rhs.denominator;
        return result.simplify();
    }
    Fraction operator- (const Fraction& rhs) const {
        Fraction result;
        result.numerator = this->numerator * rhs.denominator - rhs.numerator * this->denominator;
        result.denominator = this->denominator * rhs.denominator;
        return result.simplify();
    }
    Fraction operator* (const Fraction& rhs) const {
        Fraction result;
        result.numerator = this->numerator * rhs.numerator;
        result.denominator = this->denominator * rhs.denominator;
        return result.simplify();
    }
    Fraction operator/ (const Fraction& rhs) const {
        Fraction result;
        result.numerator = this->numerator * rhs.denominator;
        result.denominator = this->denominator * rhs.numerator;
        return result.simplify();
    }
    Fraction simplify() {
        if (denominator < 0) {
            numerator = -numerator;
            denominator = -denominator;
        }
        int cf = gcd(abs(this->numerator), abs(this->denominator));
        this->numerator /= cf;
        this->denominator /= cf;
        return *this;
    }

    //重载<<运算符，使分数可以格式化输出
    friend ostream& operator<<(ostream& os, const Fraction& fraction) {
        if (fraction.denominator == 1) {
            os << fraction.numerator;
        } else {
            os << fraction.numerator << "/" << fraction.denominator;
        }
        return os;
    }
private:
    //最大公约数递归
    int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }
};

//输入数组，返回数组，元素为每组组合，便于使用多项式定理
vector<vector<int>> combination(vit begin, vit end, int n) {
    vector<vector<int>> result;
    if (n == 0) {
        result.push_back(vector<int>());
        return result;
    }
    if (end - begin < n) return result;

    if (n == 1) {
        for (auto it = begin; it != end; ++it) {
            result.push_back({*it});
        }
        return result;
    }

    // 递归生成组合
    auto rest = combination(begin + 1, end, n - 1);
    for (auto& vec : rest) {
        vec.insert(vec.begin(), *begin);
        result.push_back(vec);
    }

    auto without_first = combination(begin + 1, end, n);
    result.insert(result.end(), without_first.begin(), without_first.end());

    return result;
}

vector<Fraction> lagrange_inter() {
    vector<int> x, y;
    string coord;

    // 读取输入点
    printf("请输入坐标对以,为间隔，空行回车终止");
    while (getline(cin, coord) ){
        if (coord.empty()) break;
        size_t pos = coord.find(',');
        int xi = stoi(coord.substr(0, pos));
        int yi = stoi(coord.substr(pos + 1));
        x.push_back(xi);
        y.push_back(yi);
        printf("请输入坐标对以,为间隔，空行回车终止");
    }

    int n = x.size();
    vector<Fraction> coefficients(n, Fraction(0));

    for (int i = 0; i < n; ++i) {
        // 计算基函数 l_i(x) 的系数
        vector<Fraction> li_coeff(n, Fraction(0));
        li_coeff[0] = Fraction(1);  // 常数项初始化为1

        Fraction denominator(1);

        // 构造 ∏(x - x_j), j ≠ i
        for (int j = 0; j < n; ++j) {
            if (j == i) continue;

            denominator = denominator * Fraction(x[i] - x[j]);

            // 多项式乘以 (x - x_j)
            vector<Fraction> new_coeff(n, Fraction(0));
            for (int k = 0; k < n; ++k) {
                if (li_coeff[k].numerator != 0) {
                    // 乘以 x
                    if (k + 1 < n) {
                        new_coeff[k + 1] = new_coeff[k + 1] + li_coeff[k];
                    }
                    // 乘以 -x_j
                    new_coeff[k] = new_coeff[k] + li_coeff[k] * Fraction(-x[j]);
                }
            }
            li_coeff = new_coeff;
        }

        // 乘以 y_i / denominator
        Fraction scale = Fraction(y[i]) / denominator;
        for (int k = 0; k < n; ++k) {
            coefficients[k] = coefficients[k] + li_coeff[k] * scale;
        }
    }

    return coefficients;
}


//获取表达式，格式化输出
string formatize(const vector<Fraction>& a) {
    string out = "f(x)=";
    bool first_term = true;

    for (int i = a.size() - 1; i >= 0; --i) {
        if (a[i].numerator == 0) continue;

        if (!first_term) {
            out += (a[i].numerator > 0) ? "+" : "";
        }

        if (i == 0) {
            // 常数项
            out += to_string(a[i].numerator);
            if (a[i].denominator != 1) {
                out += "/" + to_string(a[i].denominator);
            }
        } else {
            // 非常数项
            if (a[i].numerator < 0) {
                out += "-";
                Fraction temp = a[i];
                temp.numerator = -temp.numerator;
                if (temp.numerator != 1 || temp.denominator != 1) {
                    out += "(" + to_string(temp.numerator);
                    if (temp.denominator != 1) {
                        out += "/" + to_string(temp.denominator);
                    }
                    out += ")";
                }
            } else {
                if (a[i].numerator != 1 || a[i].denominator != 1) {
                    out += "(" + to_string(a[i].numerator);
                    if (a[i].denominator != 1) {
                        out += "/" + to_string(a[i].denominator);
                    }
                    out += ")";
                }
            }

            out += "x";
            if (i > 1) {
                out += "^" + to_string(i);
            }
        }

        first_term = false;
    }

    if (out == "f(x)=") out += "0";
    return out;
}

int main() {
    vector<Fraction> coeffs = lagrange_inter();
    cout << formatize(coeffs) << endl;
    return 0;
}