#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 我們要找 {n} 的所有因數 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide {sum} @tts [next] 先把總和歸零 @layout sidebar:50 open:container close:locals
    vector<int> factors; //@ @guide {factors} @tts [next] 準備一個空向量來存放找到的因數 @layout sidebar:50 open:container close:locals
    for (int i = 1; i <= n; i++) { //@ @guide {i} @tts [next] 開始從 1 到 {n} 逐一檢查 | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) { //@ @guide {i} @tts [next] 檢查 {n} 能不能被 {i} 整除 | @2 [next] 繼續檢查下一個數字 @layout sidebar:50 open:container close:locals
            sum += i;     //@ @guide {sum} {factors} @tts [next] {i} 是因數，加進總和，同時存進向量 @layout sidebar:50 open:container close:locals
            factors.push_back(i); //@ @guide {sum} {factors} @tts [next] 把 {i} 放進因數向量 @layout sidebar:50 open:container close:locals
        }
    }
    return 0;           //@ @guide {sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數向量是 {factors} @layout sidebar:60 open:container close:locals
}