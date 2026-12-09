#include <iostream>
#include <string>
#include <algorithm>
#include <functional>
using namespace std;

// 十进制 -> k进制字符串（支持负数、k>=2）
string to_base(long long num, int k) {
    if (num == 0) return "0";
    bool neg = num < 0;
    unsigned long long x = neg ? -(unsigned long long)num : num;
    string s;
    const char digits[] = "0123456789ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz";
    while (x) {
        s += digits[x % k];
        x /= k;
    }
    if (neg) s += '-';
    reverse(s.begin(), s.end());
    return s;
}

// k进制字符串 -> 十进制（返回 long long）
long long from_base(const string& s, int k) {
    long long res = 0;
    bool neg = false;
    int start = 0;
    if (!s.empty() && s[0] == '-') { neg = true; start = 1; }
    auto val = [&](char c) -> int {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
        if (c >= 'a' && c <= 'z') return c - 'a' + 36;
        return -1; // invalid
    };
    for (int i = start; i < (int)s.size(); i++) {
        res = res * k + val(s[i]);
    }
    return neg ? -res : res;
}

// k进制字符串哈希：将k进制串视为一个base-k大整数，对mod取模
// 用途：快速比较两个k进制串是否相等、作为unordered_map的key等
// hash_val = (s[0]*k^(n-1) + s[1]*k^(n-2) + ... + s[n-1]) % mod
unsigned long long kbase_hash(const string& s, int k, unsigned long long mod = 1000000007ULL) {
    unsigned long long h = 0;
    int start = 0;
    if (!s.empty() && s[0] == '-') start = 1; // 符号不参与哈希
    auto val = [&](char c) -> unsigned long long {
        if (c >= '0' && c <= '9') return c - '0';
        if (c >= 'A' && c <= 'Z') return c - 'A' + 10;
        if (c >= 'a' && c <= 'z') return c - 'a' + 36;
        return 0;
    };
    for (int i = start; i < (int)s.size(); i++) {
        h = (h * k + val(s[i])) % mod;
    }
    return h;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // ====== 示例1：基本转换演示 ======
    cout << "=== 基本转换 ===" << "\n";
    cout << "255 -> 16进制: " << to_base(255, 16) << "\n";   // FF
    cout << "255 -> 2进制:  " << to_base(255, 2) << "\n";    // 11111111
    cout << "255 -> 8进制:  " << to_base(255, 8) << "\n";    // 377
    cout << "100 -> 36进制: " << to_base(100, 36) << "\n";   // 2S
    cout << "-42 -> 2进制:  " << to_base(-42, 2) << "\n";    // -101010
    cout << "0 -> 7进制:    " << to_base(0, 7) << "\n";      // 0

    // ====== 示例2：反向转换 ======
    cout << "\n=== 反向转换 ===" << "\n";
    cout << "FF (16) -> 10进制:   " << from_base("FF", 16) << "\n";     // 255
    cout << "11111111 (2) -> 10:  " << from_base("11111111", 2) << "\n";// 255
    cout << "2S (36) -> 10进制:   " << from_base("2S", 36) << "\n";     // 100
    cout << "-101010 (2) -> 10:   " << from_base("-101010", 2) << "\n";// -42

    // ====== 示例3：k进制哈希 ======
    cout << "\n=== k进制哈希 ===" << "\n";
    cout << "hash('FF', 16):      " << kbase_hash("FF", 16) << "\n";
    cout << "hash('ff', 16):      " << kbase_hash("ff", 16) << "\n";
    cout << "hash('255', 10):     " << kbase_hash("255", 10) << "\n";
    cout << "hash('11111111', 2): " << kbase_hash("11111111", 2) << "\n";
    cout << "hash('-FF', 16):     " << kbase_hash("-FF", 16) << "\n";
    // 验证：同一数值不同表示的哈希值一般不同（因为哈希基于字符串而非数值）
    // 如需数值等价比较，应先 from_base 再比数值

    // ====== 示例4：交互式转换 ======
    cout << "\n=== 交互模式 ===" << "\n";
    cout << "输入格式: op num k\n";
    cout << "  op=1: 十进制num转k进制\n";
    cout << "  op=2: k进制字符串num转十进制\n";
    cout << "  op=3: k进制字符串num的哈希值\n";
    cout << "  op=0: 退出\n";

    int op, k;
    string num_str;
    while (cin >> op && op != 0) {
        if (op == 1) {
            long long num; cin >> num >> k;
            cout << to_base(num, k) << "\n";
        } else if (op == 2) {
            cin >> num_str >> k;
            cout << from_base(num_str, k) << "\n";
        } else if (op == 3) {
            cin >> num_str >> k;
            cout << kbase_hash(num_str, k) << "\n";
        } else {
            cout << "无效操作\n";
        }
    }

    return 0;
}