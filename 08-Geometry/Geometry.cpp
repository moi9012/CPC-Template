
#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cmath>
#include <cassert>
using namespace std;

using ld = long double;

const ld eps = 1e-10L;
const ld PI = acosl(-1.0L);

int sgn(ld x) {
    return (x > eps) - (x < -eps);
}

bool isZero(ld x) {
    return sgn(x) == 0;
}

bool equal_(ld a, ld b) {
    return isZero(a - b);
}

struct Point {
    ld x, y;

    Point(ld x = 0, ld y = 0) : x(x), y(y) {}

    Point operator+(const Point& p) const {
        return {x + p.x, y + p.y};
    }

    Point operator-(const Point& p) const {
        return {x - p.x, y - p.y};
    }

    Point operator*(ld k) const {
        return {x * k, y * k};
    }

    Point operator/(ld k) const {
        return {x / k, y / k};
    }

    bool operator==(const Point& p) const {
        return equal_(x, p.x) && equal_(y, p.y);
    }

    // 必须使用精确字典序，保证 sort 的合法性
    bool operator<(const Point& p) const {
        if (x != p.x) return x < p.x;
        return y < p.y;
    }
};

using Vector = Point;

// 点积
ld dot(Point a, Point b) {
    return a.x * b.x + a.y * b.y;
}

// 叉积
ld cross(Point a, Point b) {
    return a.x * b.y - a.y * b.x;
}

// 三点叉积
ld cross(Point a, Point b, Point c) {
    return cross(b - a, c - a);
}

// 向量长度平方
ld norm2(Point a) {
    return dot(a, a);
}

// 向量长度
ld length(Point a) {
    return sqrtl(norm2(a));
}

// 两点距离
ld dist(Point a, Point b) {
    return length(a - b);
}

// 向量夹角，返回弧度
ld angle(Point a, Point b) {
    return atan2l(cross(a, b), dot(a, b));
}

// 逆时针旋转 rad 弧度
Point rotate(Point a, ld rad) {
    ld c = cosl(rad), s = sinl(rad);
    return {a.x * c - a.y * s,
            a.x * s + a.y * c};
}

// 单位向量
Point unit(Point a) {
    return a / length(a);
}

// 向量逆时针旋转 90°
Point normal(Point a) {
    return {-a.y, a.x};
}

// 判断三个点的转向
// 1: 逆时针，-1: 顺时针，0: 共线
int orientation(Point a, Point b, Point c) {
    return sgn(cross(a, b, c));
}

// 判断两向量是否平行
bool parallel(Point a, Point b) {
    return isZero(cross(a, b));
}

// 判断两向量是否垂直
bool perpendicular(Point a, Point b) {
    return isZero(dot(a, b));
}

// 两点中点
Point midpoint(Point a, Point b) {
    return (a + b) / 2.0L;
}

// 点是否重合
bool samePoint(Point a, Point b) {
    return a == b;
}

struct Line {
    Point a, b;

    Line() {}

    Line(Point a, Point b) : a(a), b(b) {}

    Point direction() const {
        return b - a;
    }
};

// 点到直线的投影
Point projection(Point p, Line l) {
    Point v = l.direction();
    return l.a + v * (dot(p - l.a, v) / norm2(v));
}

// 点关于直线的对称点
Point reflection(Point p, Line l) {
    return projection(p, l) * 2 - p;
}

// 点到直线距离
ld pointToLineDist(Point p, Line l) {
    return fabsl(cross(l.direction(), p - l.a))
           / length(l.direction());
}

// 点到线段距离
ld pointToSegmentDist(Point p, Point a, Point b) {
    Point v = b - a;

    if (isZero(norm2(v))) return dist(p, a);

    ld t = dot(p - a, v) / norm2(v);
    t = max(0.0L, min(1.0L, t));

    return dist(p, a + v * t);
}

// 判断点是否在线段上（包含端点）
bool pointOnSegment(Point p, Point a, Point b) {
    if (orientation(a, b, p) != 0) return false;

    return sgn(dot(p - a, p - b)) <= 0;
}

// 判断点是否在线段内部（不包含端点）
bool pointStrictlyOnSegment(Point p, Point a, Point b) {
    return pointOnSegment(p, a, b)
        && !(p == a) && !(p == b);
}

// 判断两条直线是否平行
bool parallel(Line l1, Line l2) {
    return isZero(cross(l1.direction(), l2.direction()));
}

// 求两条直线交点
// 返回 false 表示平行或重合
bool lineIntersection(Line l1, Line l2, Point& ans) {
    Point u = l1.direction();
    Point v = l2.direction();

    ld d = cross(u, v);

    if (isZero(d)) return false;

    ld t = cross(l2.a - l1.a, v) / d;
    ans = l1.a + u * t;

    return true;
}

// 判断两线段是否相交（包含端点）
bool segmentIntersect(Point a, Point b,
                      Point c, Point d) {
    if (max(a.x, b.x) < min(c.x, d.x) - eps) return false;
    if (max(c.x, d.x) < min(a.x, b.x) - eps) return false;
    if (max(a.y, b.y) < min(c.y, d.y) - eps) return false;
    if (max(c.y, d.y) < min(a.y, b.y) - eps) return false;

    int c1 = orientation(a, b, c);
    int c2 = orientation(a, b, d);
    int c3 = orientation(c, d, a);
    int c4 = orientation(c, d, b);

    return c1 * c2 <= 0 && c3 * c4 <= 0;
}

// 两条线段之间的最短距离
ld segmentDist(Point a, Point b,
               Point c, Point d) {
    if (segmentIntersect(a, b, c, d)) return 0;

    return min({
        pointToSegmentDist(a, c, d),
        pointToSegmentDist(b, c, d),
        pointToSegmentDist(c, a, b),
        pointToSegmentDist(d, a, b)
    });
}

// 求线段与直线的交点
// 假设线段不与直线重合
bool segmentLineIntersection(
    Point a, Point b, Line l, Point& ans
) {
    ld c1 = cross(l.direction(), a - l.a);
    ld c2 = cross(l.direction(), b - l.a);

    if (isZero(c1) && isZero(c2)) return false;
    if (sgn(c1) * sgn(c2) > 0) return false;

    ld t = c1 / (c1 - c2);
    ans = a + (b - a) * t;

    return true;
}

using Polygon = vector<Point>;

// 多边形有向面积（逆时针为正）
ld signedPolygonArea(const Polygon& p) {
    ld area = 0;
    int n = p.size();

    for (int i = 0; i < n; i++) {
        area += cross(p[i], p[(i + 1) % n]);
    }

    return area / 2.0L;
}

// 多边形面积
ld polygonArea(const Polygon& p) {
    return fabsl(signedPolygonArea(p));
}

// 多边形周长
ld polygonPerimeter(const Polygon& p) {
    ld ans = 0;
    int n = p.size();

    for (int i = 0; i < n; i++) {
        ans += dist(p[i], p[(i + 1) % n]);
    }

    return ans;
}

// 多边形重心
// 要求多边形面积非零
Point polygonCentroid(const Polygon& p) {
    ld area6 = 0;
    Point ans(0, 0);

    int n = p.size();

    for (int i = 0; i < n; i++) {
        Point a = p[i];
        Point b = p[(i + 1) % n];

        ld c = cross(a, b);
        area6 += c;
        ans = ans + (a + b) * c;
    }

    if (isZero(area6)) return Point(0, 0);

    return ans / (3.0L * area6);
}

// 判断点在多边形中的位置
// 1: 内部，0: 边界，-1: 外部
int pointInPolygon(Point p, const Polygon& poly) {
    int n = poly.size();
    int winding = 0;

    for (int i = 0; i < n; i++) {
        Point a = poly[i];
        Point b = poly[(i + 1) % n];

        if (pointOnSegment(p, a, b)) return 0;

        if (a.y <= p.y) {
            if (b.y > p.y && orientation(a, b, p) > 0)
                winding++;
        } else {
            if (b.y <= p.y && orientation(a, b, p) < 0)
                winding--;
        }
    }

    return winding == 0 ? -1 : 1;
}

// 判断多边形是否为凸多边形
// 不允许存在非共线的凹角
bool isConvex(const Polygon& p) {
    int n = p.size();
    if (n < 3) return false;

    int dir = 0;

    for (int i = 0; i < n; i++) {
        int s = orientation(
            p[i],
            p[(i + 1) % n],
            p[(i + 2) % n]
        );

        if (s == 0) continue;

        if (dir == 0) dir = s;
        else if (dir != s) return false;
    }

    return true;
}

Polygon convexHull(Polygon p) {
    sort(p.begin(), p.end());

    // 去重
    p.erase(unique(p.begin(), p.end()), p.end());

    int n = p.size();

    if (n <= 1) return p;

    Polygon h(2 * n);
    int k = 0;

    // 下凸壳
    for (int i = 0; i < n; i++) {
        while (k >= 2 &&
               orientation(h[k - 2], h[k - 1], p[i]) <= 0) {
            k--;
        }

        h[k++] = p[i];
    }

    // 上凸壳
    int t = k + 1;

    for (int i = n - 2; i >= 0; i--) {
        while (k >= t &&
               orientation(h[k - 2], h[k - 1], p[i]) <= 0) {
            k--;
        }

        h[k++] = p[i];
    }

    h.resize(k - 1);
    return h;
}

// 凸包直径（最远点对距离平方）
// 输入必须是凸包，且顶点按逆时针排列
ld convexDiameter2(const Polygon& p) {
    int n = p.size();

    if (n <= 1) return 0;
    if (n == 2) return norm2(p[0] - p[1]);

    int j = 1;
    ld ans = 0;

    for (int i = 0; i < n; i++) {
        int ni = (i + 1) % n;

        while (
            cross(p[ni] - p[i],
                  p[(j + 1) % n] - p[i])
            >
            cross(p[ni] - p[i], p[j] - p[i]) + eps
        ) {
            j = (j + 1) % n;
        }

        ans = max(ans, norm2(p[i] - p[j]));
        ans = max(ans, norm2(p[ni] - p[j]));
    }

    return ans;
}

// 凸包直径
ld convexDiameter(const Polygon& p) {
    return sqrtl(convexDiameter2(p));
}

struct Circle {
    Point o;
    ld r;

    Circle() {}

    Circle(Point o, ld r) : o(o), r(r) {}
};

// 圆面积
ld circleArea(Circle c) {
    return PI * c.r * c.r;
}

// 圆周长
ld circlePerimeter(Circle c) {
    return 2 * PI * c.r;
}

// 判断点与圆的位置关系
// 1: 圆外，0: 圆上，-1: 圆内
int pointInCircle(Point p, Circle c) {
    return sgn(norm2(p - c.o) - c.r * c.r);
}

// 判断直线与圆是否相交
bool lineCircleIntersect(Line l, Circle c) {
    return pointToLineDist(c.o, l) <= c.r + eps;
}

// 求直线与圆的交点
// 返回交点数量，交点写入 ans
int lineCircleIntersection(
    Line l, Circle c, Point ans[]
) {
    Point v = l.direction();

    ld t = dot(c.o - l.a, v) / norm2(v);
    Point foot = l.a + v * t;

    ld d2 = norm2(foot - c.o);
    ld r2 = c.r * c.r;

    if (d2 > r2 + eps) return 0;

    ld h2 = max(0.0L, r2 - d2);
    Point offset = unit(v) * sqrtl(h2);

    ans[0] = foot - offset;

    if (isZero(h2)) return 1;

    ans[1] = foot + offset;
    return 2;
}

// 求两圆交点
// 返回交点数量，交点写入 ans
// 0: 无交点，1: 相切，2: 两个交点
int circleIntersection(
    Circle a, Circle b, Point ans[]
) {
    Point v = b.o - a.o;
    ld d = length(v);

    if (isZero(d)) return 0;

    if (d > a.r + b.r + eps) return 0;
    if (d < fabsl(a.r - b.r) - eps) return 0;

    ld x = (d * d + a.r * a.r - b.r * b.r)
           / (2 * d);

    ld h2 = a.r * a.r - x * x;

    if (h2 < -eps) return 0;

    Point mid = a.o + v * (x / d);
    Point offset = normal(v) * (sqrtl(max(0.0L, h2)) / d);

    ans[0] = mid - offset;

    if (isZero(h2)) return 1;

    ans[1] = mid + offset;
    return 2;
}

// 两圆圆心距离
ld circleCenterDist(Circle a, Circle b) {
    return dist(a.o, b.o);
}

// 判断两圆是否相交或相切
bool circleIntersect(Circle a, Circle b) {
    ld d = dist(a.o, b.o);

    return d <= a.r + b.r + eps &&
           d + min(a.r, b.r) + eps >= max(a.r, b.r);
}

struct Triangle {
    Point a, b, c;

    Triangle(Point a, Point b, Point c)
        : a(a), b(b), c(c) {}
};

// 三角形面积
ld triangleArea(Point a, Point b, Point c) {
    return fabsl(cross(a, b, c)) / 2.0L;
}

// 海伦公式
ld heronArea(ld a, ld b, ld c) {
    ld p = (a + b + c) / 2.0L;

    return sqrtl(max(
        0.0L, p * (p - a) * (p - b) * (p - c)
    ));
}

// 三角形重心
Point triangleCentroid(Point a, Point b, Point c) {
    return (a + b + c) / 3.0L;
}

// 三角形外心
// 返回 false 表示三点共线
bool circumcenter(
    Point a, Point b, Point c, Point& o
) {
    Point mid1 = midpoint(a, b);
    Point mid2 = midpoint(a, c);

    Line l1(mid1, mid1 + normal(b - a));
    Line l2(mid2, mid2 + normal(c - a));

    return lineIntersection(l1, l2, o);
}

// 三角形外接圆半径
ld circumradius(Point a, Point b, Point c) {
    ld area = triangleArea(a, b, c);

    if (isZero(area)) return 0;

    return dist(a, b) * dist(b, c) * dist(c, a)
           / (4 * area);
}

// 三角形内切圆半径
ld inradius(Point a, Point b, Point c) {
    ld area = triangleArea(a, b, c);

    ld perimeter = dist(a, b)
                 + dist(b, c)
                 + dist(c, a);

    if (isZero(perimeter)) return 0;

    return 2 * area / perimeter;
}

// 三角形内心
Point incenter(Point a, Point b, Point c) {
    ld A = dist(b, c);
    ld B = dist(a, c);
    ld C = dist(a, b);

    return (a * A + b * B + c * C) / (A + B + C);
}

int half(Point p) {
    return (p.y > 0 || (p.y == 0 && p.x >= 0)) ? 0 : 1;
}

// 极角排序
bool polarCmp(Point a, Point b) {
    if (half(a) != half(b))
        return half(a) < half(b);

    ld c = cross(a, b);

    if (!isZero(c))
        return c > 0;

    return norm2(a) < norm2(b);
}

// 将向量按极角排序
void polarSort(vector<Point>& p) {
    sort(p.begin(), p.end(), polarCmp);
}

int main() {
    cout << fixed << setprecision(10);

    // 1. 三角形面积
    Point a(0, 0), b(4, 0), c(0, 3);

    cout << "Triangle Area: "
         << triangleArea(a, b, c) << '\n';

    // 2. 多边形面积
    Polygon poly = {
        {0, 0}, {4, 0}, {4, 3}, {0, 3}
    };

    cout << "Polygon Area: "
         << polygonArea(poly) << '\n';

    // 3. 点在多边形内
    cout << "Point In Polygon: "
         << pointInPolygon({2, 1}, poly) << '\n';

    // 4. 凸包
    Polygon points = {
        {0, 0}, {1, 1}, {2, 2},
        {2, 0}, {0, 2}, {1, 0}
    };

    Polygon hull = convexHull(points);

    cout << "Convex Hull Size: "
         << hull.size() << '\n';

    // 5. 凸包直径
    cout << "Convex Diameter: "
         << convexDiameter(hull) << '\n';

    // 6. 直线交点
    Line l1({0, 0}, {2, 2});
    Line l2({0, 2}, {2, 0});

    Point intersection;

    if (lineIntersection(l1, l2, intersection)) {
        cout << "Intersection: "
             << intersection.x << " "
             << intersection.y << '\n';
    }

    // 7. 圆与圆交点
    Circle cir1({0, 0}, 2);
    Circle cir2({2, 0}, 2);

    Point ans[2];

    int cnt = circleIntersection(cir1, cir2, ans);

    cout << "Circle Intersection Count: "
         << cnt << '\n';

    return 0;
}
