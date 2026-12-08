#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 我們要找 12 的所有因數，先把 n 設為 12 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide {sum} @tts [next] sum 用來累加所有因數，初始為 0
    vector<int> factors; //@ @guide {factors} @tts [next] factors 這個向量會裝找到的每一個因數 @layout sidebar:55 open:container
    for (int i = 1; i <= n; i++) {  //@ @guide {i} @tts [next] 開始從 1 試到 12，看哪些數能整除 n | @2 [next] 這一輪試完了，看還有沒有下一個數要試
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 i 能不能整除 n | @2 [next] 這個 i 已經判斷過了，繼續看下一個
            sum += i;      //@ @guide {sum} {i} @tts [next] i 是因數，把 {i} 加進 sum，sum 變成 {sum} @layout pop:factors
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 放進 factors 裡 @layout pop:factors
        }
    }
    return 0;           //@ @guide {sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數清單是 {factors} @layout sidebar:60 open:container
}