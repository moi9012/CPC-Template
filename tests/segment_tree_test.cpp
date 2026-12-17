#include <cassert>
#include <climits>
#include <functional>
#include <vector>
#include <CPCL/DS/SegmentTree.hpp>
int main(){
 CPCL::SegmentTree<long long> empty(0); assert(empty.query(0,0)==LLONG_MAX);
 std::vector<long long>a{5,2,7,1,9}; CPCL::SegmentTree<long long> st(a);
 assert(st.query(0,5)==1 && st.query(1,4)==1 && st.query(2,2)==LLONG_MAX);
 assert(st.get(3)==1); st.set(3,8); assert(st.query(0,5)==2 && st.query(3,5)==8);
 st.set(1,12); assert(st.query(0,3)==5);
 std::vector<long long>b{-8,-3,-10,4}; CPCL::SegmentTree<long long> neg(b);
 assert(neg.query(0,4)==-10); neg.set(2,LLONG_MAX-1); assert(neg.query(0,4)==-8);
 using Op=std::function<long long(const long long&,const long long&)>;
 CPCL::SegmentTree<long long,Op> sum(std::vector<long long>{1,2,3,4},0,
 [](const long long&x,const long long&y){return x+y;});
 assert(sum.query(0,4)==10 && sum.query(1,3)==5); sum.set(0,10); assert(sum.query(0,2)==12);
}
