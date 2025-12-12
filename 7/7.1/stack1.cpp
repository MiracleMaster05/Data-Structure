#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <stdexcept>

using namespace std;

// Stack 接口与实现

template <class T>
class Stack {
public:
    virtual ~Stack() = default;
    virtual void clear() = 0;
    virtual bool push(const T& item) = 0;     // 入栈，成功返回 true
    virtual bool pop(T& item) = 0;            // 出栈到 item，成功返回 true
    virtual bool isEmpty() const = 0;         // 判空
    virtual bool isFull()  const = 0;         // 判满（顺序栈用容量判断；这里无上限，固定返回 false）
};

// 用 vector 做一个简单顺序栈实现，匹配上面接口
template <class T>
class VecStack : public Stack<T> {
    vector<T> st;
public:
    void clear() override { st.clear(); }
    bool push(const T& item) override { st.push_back(item); return true; }
    bool pop(T& item) override {
        if (st.empty()) return false;
        item = st.back(); st.pop_back(); return true;
    }
    bool isEmpty() const override { return st.empty(); }
    bool isFull()  const override { return false; }
};

// 字符串转化为 Token流

enum class TokenKind { Number, Op, End };

struct Token {
    TokenKind kind;
    long long value = 0; // 当 kind==Number 时有效
    char op = 0;       // 当 kind==Op     时有效
};

// Token 流包括数字、运算符、结束符 '='
// 约定 token 之间用空格分隔；数字允许前缀负号（比如 -12）
static vector<Token> tokenize(const string& line) {
    vector<Token> out;
    istringstream iss(line);
    string token;
    while (iss >> token) {
        if (token == "=") {
            out.push_back({TokenKind::End});
            break;
        }
        else if (token.length()==1 && (token[0]== '+' || token[0]=='-' || token[0]=='*' || token[0]=='/')) {
            out.push_back({TokenKind::Op, 0, token[0]});  // 处理符号
        }
        else {
            try {   // 处理数字
                size_t idx;
                long long val = stoll(token, &idx);
                if (idx != token.length()) {
                    throw runtime_error("bad token: " + token);
                }
                out.push_back({TokenKind::Number, val});
            } catch (const invalid_argument&) {
                throw runtime_error("bad token: " + token);
            } catch (const out_of_range&) {
                throw runtime_error("number out of range: " + token);
            }
        }
    }
    return out;
}

// 计算器
class Calculator {
private:
    VecStack<long long> s; // 整数运算

    // 从栈顶“弹出两个操作数”，并按“左操作数 op 右操作数”的顺序返回
    // 先弹出右操作数 rhs，再弹出左操作数 lhs
    bool GetTwoOperands(long long& lhs, long long& rhs) {
        long long x, y;
        if (!s.pop(x)) return false; // x 是 rhs
        if (!s.pop(y)) return false; // y 是 lhs
        lhs = y; rhs = x;
        return true;
    }

    // 按运算符 op 计算：把结果再压回栈
    void Compute(char op) {
        // 1) 调用 GetTwoOperands(lhs,rhs)，若失败则抛错（表达式不合法）
        long long lhs, rhs;
        if (!GetTwoOperands(lhs, rhs)) {
            throw runtime_error("expression error: Invalid.");
        }
        int result;
        if (op == '+') {
            result = lhs + rhs;
        }
        else if (op == '-') {
            result = lhs - rhs;
        }
        else if (op == '*') {
            result = lhs * rhs;
        }
        else if (op == '/') {
            if (rhs == 0) {
                throw runtime_error("expression error: Divide by zero.");
            }
            result = lhs / rhs;
        }
        s.push(result);
    }

public:
    Calculator() = default;
    void Clear() { s.clear(); }

    // 对一串“后缀表达式的 token 流”进行求值；遇到 End 返回结果（栈顶唯一元素）
    long long EvalueuatePostfix(const vector<Token>& ts) {
        for (const auto& t : ts) {
            if (t.kind == TokenKind::Number) {
                s.push(t.value);  // 数字：直接入栈
            }
            else if (t.kind == TokenKind::Op) {
                Compute(t.op);  // 运算符：调用 Compute 计算
            }
            else if (t.kind == TokenKind::End) {
                // End：从栈取出结果；检查栈情况，要求此时栈中应只剩一个数
                long long result;
                if (!s.pop(result)) {
                    throw runtime_error("expression error: No result.");
                }
                else if (!s.isEmpty()) {
                    throw runtime_error("expression error: Extra elements in stack.");
                }
                return result;
            }
        }
        return -1;
    }
};

int main() {
    Calculator calc;

    cout << "输入后缀表达式（空格分隔，末尾以 '=' 结束）：\n";

    string line;
    while (true) {
        cout << "> ";
        if (!std::getline(cin, line)) break;
        else if (line == "quit" || line == "exit") break;

        try {
            calc.Clear();
            auto tokens = tokenize(line);
            long long ans = calc.EvalueuatePostfix(tokens);
            cout << "结果 = " << ans << endl;
        } catch (const exception& e) {
            cerr << "[错误] " << e.what() << endl;
        }
    }
    return 0;
}