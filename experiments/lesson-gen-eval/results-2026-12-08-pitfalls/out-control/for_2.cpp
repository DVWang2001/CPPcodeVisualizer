#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide [初始化] n={n} @tts [next] 我們要找 12 的所有因數，先把目標數字 n 設為 {n} @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide [初始化] sum={sum} @tts [next] 因數總和 sum 先歸零 @layout sidebar:50 open:container close:locals
    vector<int> factors;  //@ @guide [初始化] factors={factors} @tts [next] 建立一個空向量 factors，用來記錄找到的因數 @layout sidebar:50 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide [迴圈開始] i={i} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide [判斷] n % i = {n % i} @tts [next] 檢查 {n} 除以 {i} 餘不等於零 | @2 [next] 繼續判斷下一個 i @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide [找到因數] sum={sum} @tts [next] {i} 是 {n} 的因數，把它加進總和 @layout sidebar:50 open:container close:locals
            factors.push_back(i);  //@ @guide [找到因數] factors={factors} @tts [next] 同時把 {i} 記錄進 factors 向量 @layout sidebar:50 open:container close:locals
        }
    }
    return 0;           //@ @guide [結束] sum={sum} factors={factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因子清單是 {factors}，程式結束 @layout sidebar:60 open:container close:locals
}