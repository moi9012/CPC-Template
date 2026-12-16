#include <iostream>
#include <iomanip>
#include <cmath>

using namespace std;

// 自适应辛普森积分模板
// 包含：三点辛普森公式、复合辛普森（固定步数）、自适应辛普森（ASI）

// ---- 被积函数，按题目替换 ----
// x : 积分变量    返回值 : f(x)
double f(double x) {
  return 1.0 / x;  // 示例：换成分段函数时按区间判断
}

// ---- 三点辛普森公式 ----
// 用 [l, r] 上的抛物线（过 l、mid、r 三点）近似 f，给出该区间积分近似值
// l, r : 积分区间端点（要求 l < r）    返回值 : ∫[l,r] f(x)dx 的近似值
double simpson(double l, double r) {
  double mid = (l + r) / 2;  // mid : 区间中点，抛物线的第三个采样点
  return (r - l) / 6.0 * (f(l) + 4.0 * f(mid) + f(r));
}

// ---- 自适应递归主体 ----
// 核心思想：把区间二分，若「两半近似值之和」与「整体近似值」之差足够小，
//          说明当前精度已够，接受并做 Richardson 外推修正；否则继续二分。
// l, r   : 当前区间端点
// eps    : 当前区间被分配到的精度预算（每递归一层减半）
// whole  : 当前区间不分半时的三点辛普森值 simpson(l, r)，由调用方传入以避免重算
// 返回值 : ∫[l,r] f(x)dx 的近似值
double asr(double l, double r, double eps, double whole) {
  double mid = (l + r) / 2;    // mid : 二分点
  double L = simpson(l, mid);  // L : 左半区间的辛普森近似值
  double R = simpson(mid, r);  // R : 右半区间的辛普森近似值

  // 15 * eps：辛普森误差按 h^4 缩放，二分后误差变为 1/16，故阈值为 15 倍
  if (fabs(L + R - whole) <= 15.0 * eps)
    // Richardson 外推：把主要误差项抵消掉，精度再提升一阶
    return L + R + (L + R - whole) / 15.0;

  // 精度不够，两半各自带一半预算递归
  return asr(l, mid, eps / 2.0, L) + asr(mid, r, eps / 2.0, R);
}

// ---- 对外接口 ----
// l, r : 积分区间端点        eps : 期望精度（常用 1e-10 ~ 1e-12）
// 返回值 : ∫[l,r] f(x)dx 的近似值
double integrate(double l, double r, double eps) {
  return asr(l, r, eps, simpson(l, r));
}

// ---- 复合辛普森（固定步数，非自适应） ----
// 精度可控、调用次数固定，适合 f 很贵或需要严格 O(n) 的场合
// l, r : 积分区间端点        n : 等分份数（必须是偶数）
// 返回值 : ∫[l,r] f(x)dx 的近似值，误差 O(h^4)，h = (r-l)/n
double simpson_fixed(double l, double r, int n) {
  double h = (r - l) / n;  // h : 步长
  double s = f(l) + f(r);  // s : 加权和，端点系数为 1
  for (int i = 1; i < n; i++)
    s += f(l + i * h) * (i & 1 ? 4.0 : 2.0);  // 奇数点系数 4，偶数点系数 2
  return s * h / 3.0;
}

int main() {
  // 演示：∫[1,2] 1/x dx = ln 2 ≈ 0.6931471805599453
  cout << setprecision(15) << integrate(1.0, 2.0, 1e-12) << "\n";
  cout << setprecision(15) << simpson_fixed(1.0, 2.0, 1000) << "\n";
  return 0;
}
