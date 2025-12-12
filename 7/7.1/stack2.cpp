#include <iostream>
#include <vector>
#include <string>
#include <array>
#include <cctype>
#include <cstdint>
#include <stdexcept>
#include <functional>

using namespace std;

// 索引表
enum class ToKind : uint8_t {
    Number = 0,   // 数字(可多位)
    LParen = 1,   // '('
    RParen = 2,   // ')'
    Op     = 3,   // + - * /
    End    = 4,   // 结束(行尾/等号)
    Invalid= 5,
    COUNT
};

// 词法单元
struct Token {
    ToKind kind{ToKind::Invalid};
    string  oriString;     // 原始串；Number 用它输出到后缀
    char    op{'\0'};   // 对于运算符与括号，保留字符
};

// 中缀→后缀（利用栈和索引表）
class InfixToPostfix {
public:
    InfixToPostfix() {
        initTables();
        bindHandlers();
    }

    // 将一行中缀表达式转为后缀（空格分隔）
    // 约定：行尾或遇到 '=' 视为 End
    string convert(const string& infix) {
        reset();
        src_ = infix;
        // 位置指针 pos_ 初始化，从输入表达式的起始位置开始处理
        pos_ = 0;

        while (true) {
            Token tk = nextToken();     // 简单词法分析
            if (tk.kind == ToKind::Invalid) {
            throw runtime_error("Lexical error near: " + tk.oriString);
            }
            // 使用索引表实现分派
            handlers_[static_cast<size_t>(tk.kind)](tk);
            if (tk.kind == ToKind::End) break;
        }
        return postfix_;
        }

    private:
        // 状态与表
    string src_;                // 输入缓冲（中缀表达式）
    size_t pos_{0};             // 当前处理位置
    string postfix_;            // 输出缓冲（后缀表达式）
    vector<char> opStack_;      // 运算符栈：存放 '+-*/('

    // 索引表：字符→类别；优先级表：字符→优先级
    array<ToKind, 128> charClass_{};
    array<int, 128>     prec_{};
    array<bool, 128>    isOp_{};

    // 类别→处理函数 的索引表（dispatch table）
    using Handler = function<void(const Token&)>;
    array<Handler, static_cast<size_t>(ToKind::COUNT)> handlers_{};

private:
    // 初始化“字符→类别”“优先级”等索引表
    void initTables() {
        charClass_.fill(ToKind::Invalid);
        prec_.fill(-1);  // 默认优先级为-1（表示非运算符）
        isOp_.fill(false);  // 默认非运算符

        auto setOp = [&](char c, int p){  // 设置运算符 c 的优先级为 p
            isOp_[static_cast<unsigned char>(c)] = true;
            prec_[static_cast<unsigned char>(c)] = p;
            charClass_[static_cast<unsigned char>(c)] = ToKind::Op;
        };

        setOp('+', 1); // 加减优先级为1
        setOp('-', 1);
        setOp('*', 2); // 乘除优先级为2
        setOp('/', 2);

        charClass_[static_cast<unsigned char>('(')] = ToKind::LParen;
        charClass_[static_cast<unsigned char>(')')] = ToKind::RParen;
        charClass_[static_cast<unsigned char>('=')] = ToKind::End;
        // 行尾也会被视作 End（见 nextToken）
    }

    // 绑定“类别→处理函数”的索引表
    void bindHandlers() {
        handlers_[static_cast<size_t>(ToKind::Number)] = [&](const Token& tk){ onNumber(tk); };
        handlers_[static_cast<size_t>(ToKind::LParen)] = [&](const Token& tk){ onLParen(tk); };
        handlers_[static_cast<size_t>(ToKind::RParen)] = [&](const Token& tk){ onRParen(tk); };
        handlers_[static_cast<size_t>(ToKind::Op    )] = [&](const Token& tk){ onOperator(tk); };
        handlers_[static_cast<size_t>(ToKind::End   )] = [&](const Token& tk){ onEnd(tk); };
        handlers_[static_cast<size_t>(ToKind::Invalid)] = [&](const Token& tk){
            throw runtime_error("Invalid token.");
        };
    }

    // 清理状态
    void reset() {
        postfix_.clear();
        opStack_.clear();
    }

    // 将 src_ 分割成 Token（保留空格跳过，支持多位数与小数）
    Token nextToken() {
        while (pos_ < src_.size() && isspace(static_cast<unsigned char>(src_[pos_]))) ++pos_;
        if (pos_ >= src_.size()) return Token{ToKind::End, "", '\0'};

        unsigned char c = static_cast<unsigned char>(src_[pos_]);

        // 数字（多位 + 可含一个小数点）
        if (isdigit(c) || (c=='.')) {
            size_t start = pos_;
            bool dot = (c=='.');
            ++pos_;
            while (pos_ < src_.size()) {
                unsigned char d = static_cast<unsigned char>(src_[pos_]);
                if (isdigit(d)) { ++pos_; continue; }
                if (d=='.' && !dot) { dot = true; ++pos_; continue; }
                break;
            }
            return Token{ToKind::Number, src_.substr(start, pos_-start), '\0'};
        }

        // 运算符或括号或 '='
        if (c < 128) {
            ToKind kind = charClass_[c];
            if (kind == ToKind::Op || kind == ToKind::LParen || kind == ToKind::RParen || kind == ToKind::End) {
                ++pos_;
                return Token{kind, string(1, char(c)), char(c)};
            }
        }
        // 其它字符视为非法
        ++pos_;
        return Token{ToKind::Invalid, string(1, char(c)), char(c)};
    }
    // (1) 读到“操作数”：直接输出到后缀表达式
    void onNumber(const Token& tk) {
        postfix_ += tk.oriString + " ";
    }

    // (2) 读到“左括号”：压栈
    void onLParen(const Token& tk) {
        opStack_.push_back('(');
    }

    // (3) 读到“右括号”：不停弹栈，直到遇到 '(' 为止
    void onRParen(const Token& tk) {
        if (opStack_.empty()) {
            throw runtime_error("Mismatched parentheses: no matching '('.");
        }
        while (!opStack_.empty() && opStack_.back() != '(') {
            postfix_ += opStack_.back();
            postfix_ += " ";
            opStack_.pop_back();
        }
        if (opStack_.empty()) {
            throw runtime_error("Mismatched parentheses: no matching '('.");
        }
        else {
            opStack_.pop_back(); // 弹出 '('
        }
    }

    // (4) 读到“运算符”op：弹出所有优先级 >= op 的运算符（直到栈空或遇到 '('），再把 op 压栈
    void onOperator(const Token& tk) {
        const char op = tk.op;
        const int  p  = prec_[static_cast<unsigned char>(op)];
        while (!opStack_.empty() && opStack_.back() != '(' &&
               prec_[static_cast<unsigned char>(opStack_.back())] >= p) {
            postfix_ += opStack_.back();
            postfix_ += " ";
            opStack_.pop_back();
        }
        opStack_.push_back(op);
    }

    // (5) 结束：把栈中剩余运算符全部弹出到输出；若遇到 '(' 则括号不匹配
    void onEnd(const Token&) {
        while (!opStack_.empty()) {
            if (opStack_.back() == '(') {
                throw runtime_error("Mismatched parentheses: no matching ')'.");
            }
            postfix_ += opStack_.back();
            postfix_ += " ";
            opStack_.pop_back();
        }
    }
};

int main() {
    // ios::sync_with_stdio(false);
    // cin.tie(nullptr);

    InfixToPostfix conv;
    cout << "输入中缀表达式（示例：3+4*(2-1)= 或不写= 直接回车）\n";
    string line;
    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;
        if (line == "exit" || line == "quit") break;
        try {
            string post = conv.convert(line);
            cout << "Postfix: " << post << "\n";
        } catch (const exception& e) {
            cerr << "Error: " << e.what() << "\n";
        }
    }
    return 0;
}