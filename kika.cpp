#include <bits/stdc++.h>
using namespace std;
#define rep(i, l, r) for(ll i = (l); i < (r); i++)
#define drep(i, l, r) for(long long i = (r) - 1; i >= l; i--)
#define nall(a) a.begin(), a.end()
#define uniq(a)  { \
    sort(nall(a)); \
    (a).erase(unique(nall(a)), (a).end()); \
}
#define upb(A, a) {(ll)upper_bound(nall(A), a) - A.begin()}
#define lwb(A, a) {(ll)lower_bound(nall(A), a) - A.begin()}
#define maxe(a) *max_element(nall(a))
using ll = long long;
using lll = __int128;
template<class T>
T my_abs(T x) { return x < 0 ? -x : x; }
template<class T>
T my_gcd(T a, T b) {
  a = my_abs(a);
  b = my_abs(b);
  while (b != 0) {
    T t = a % b;
    a = b;
    b = t;
  }
  return a;
}
template<class T> struct Pt {
  T x, y; 
  template<class U>Pt(Pt<U>p):x(p.x),y(p.y){}
  Pt(T x = 0, T y = 0) : x(x), y(y) {}
  Pt operator+(const Pt& o) const { return {x + o.x, y + o.y}; }//x,yごとに足す
  Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }//x,yごとに引く
  Pt operator*(T k) const { return {x * k, y * k}; }//x,y同時にk倍する
  bool operator<(const Pt& o) const { return x != o.x ? x < o.x : y < o.y; }
  bool operator==(const Pt& o) const { return x == o.x && y == o.y; }
};
template<class T> T dot(Pt<T> a, Pt<T> b)   { return a.x * b.x + a.y * b.y; }//内積
template<class T> T cross(Pt<T> a, Pt<T> b) { return a.x * b.y - a.y * b.x; }//外積
template<class T> T norm2(Pt<T> a)          { return dot(a, a); }
template<class T> struct Line {
  Pt<T> p, d;                       // 通る点 p、方向ベクトル d (d != 0)
  Line(Pt<T> a, Pt<T> b) : p(a), d(b - a) {}
};
// 点が直線のどちら側か: 正=左, 0=直線上, 負=右 ついでにこの値は平行四辺形の面積になっている　単体ではあまり使わなさそう
template<class T> T side(const Line<T>& l, Pt<T> q) { return cross(l.d, q - l.p); }

// 点と直線の距離² を分数 {分子, 分母} で返す
template<class T> pair<T,T> dist2(const Line<T>& l, Pt<T> q) {
  T c = side(l, q);
  return {c * c, norm2(l.d)};
}

// 平行・直交
template<class T> bool parallel(const Line<T>& a, const Line<T>& b) { return cross(a.d, b.d) == 0; }
template<class T> bool orthogonal(const Line<T>& a, const Line<T>& b) { return dot(a.d, b.d) == 0; }

// 同一直線か
template<class T> bool same(const Line<T>& a, const Line<T>& b) {
  return parallel(a, b) && side(a, b.p) == 0;
}
// 点 p と線分 ab の最短距離² を 分子/分母 で返す(分母 > 0)
template<class T> pair<T,T> dist2_point_segment(Pt<T> p, Pt<T> a, Pt<T> b) {
  Pt<T> ab = b - a, ap = p - a ,bp = p-b;
  T d = norm2(ab);
  if (dot(ap, ab) <= 0)  return {norm2(ap), 1};//apとabの角が90度以上なら
  if (dot(bp,-ab) <= 0) return {norm2(bp), 1};//bpとabの角が90度以上
  T c = cross(ab, ap);//面積÷底辺で高さ(=距離を出している)
  return {c * c, d};// 垂線の足が線分上: cross² / |ab|²
}
template<class T>struct Line2{//直線の方程式の形式 todo : gcdを用いた正規化
  T A,B;
  T C;
  Line2(T a,T b,T c): A(a),B(b),C(c){}
  template<class U>Line2(Line2<U> L){
    A = (L.A);
    B = (L.B);
    C = (L.C);
    if(A<0){
      A = -A;
      B = -B;
      C = -C;
    }else if(A==0&&B<0){
      B = -B;
      C = -C;
    }
    T g = my_gcd(A,B);
    A/=g;
    B/=g;
    C/=g;
  }
  Line2(Pt<T>a = {1,1},Pt<T>b = {0,0}){
    A = (a-b).y;
    B = -((a-b).x);
    C = -(A*a.x+B*a.y);
    if(A<0){
      A = -A;
      B = -B;
      C = -C;
    }else if(A==0&&B<0){
      B = -B;
      C = -C;
    }
    T g = my_gcd(A,B);
    A/=g;
    B/=g;
    C/=g;
  }
};
// 平行・直交
template<class T> bool parallel_2(const Line2<T>& a, const Line2<T>& b) {
  return a.B*b.A-a.A*b.B==0;
}
template<class T> bool orthogonal_2(const Line2<T>& a, const Line2<T>& b) {
  return a.A*b.A+a.B*b.B == 0;
}
// 同一直線か
template<class T> bool same_2(const Line2<T>& a, const Line2<T>& b) {
  return parallel_2(a, b) &&(a.A*a.C==b.A*b.C)&&(a.B*a.C==b.B*b.C);
}
template<class T>
ostream &operator<<(ostream &os,const Line2<T>&L){
  if(L.C>LLONG_MAX){
    cerr<<"値が大きすぎて出力できません"<<endl;
  }
  os<<(ll)L.A<<' '<<(ll)L.B<<' '<<(ll)L.C;
  return os; 
}
//垂直二等分線 必ず格子点を通るという性質を用いて頑張る
template<class T>Line2<T> perpendicular_bisector(const Pt<T>&a,const Pt<T>&b){
  Pt<T>ab = b-a;//aからbへの直線
  T A = 2*ab.x;
  T B  =2*ab.y;
  T C = (norm2(a)-norm2(b));
  if(A<0){
      A = -A;
      B = -B;
      C = -C;
    }else if(A==0&&B<0){
      B = -B;
      C = -C;
    }
  T g = my_gcd(A,my_gcd(B,C));
  A/=g;
  B/=g;
  C/=g;
  return Line2{A,B,C};
}
int main(){
  
}
