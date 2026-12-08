#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 我們要找 12 的所有因數，先把目標數字存進 n，目前 n={n} @layout sidebar:40 open:container
    int sum = 0;        //@ @guide {sum} @tts [next] 宣告 sum，用來累加所有因數，目前 sum={sum} @layout sidebar:40 open:container
    vector<int> factors; //@ @guide {factors} @tts [next] 建立一個空向量 factors，用來記錄找到的每個因數 @layout sidebar:50 open:container
    for (int i = 1; i <= n; i++) { //@ @guide {i} @tts [next] 開始從 1 到 n 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字 @layout sidebar:40 open:container
        if (n % i == 0) { //@ @guide {i} @tts [next] 檢查 n 除以 i 是否整除，目前 i={i} | @2 [next] 繼續檢查下一個數字 @layout sidebar:40 open:container
            sum += i;     //@ @guide {sum} {i} @tts [next] i={i} 是因數，把它加進 sum，sum 變成 {sum} @layout sidebar:40 open:container
            factors.push_back(i); //@ @guide {factors} @tts [next] 把 i={i} 放進 factors 尾端，目前因子清單是 {factors} @layout sidebar:50 open:container
        }
    }
    return 0;           //@ @guide {sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數清單是 {factors} @layout sidebar:50 open:container
}