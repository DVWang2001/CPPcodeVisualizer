#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide {n} @tts [next] 我們先把 n 設為 {n}，這個數字要找出所有因數並加總 @layout sidebar:40 open:container
    int sum = 0;        //@ @guide {sum} @tts [next] sum 用來累加所有因數，初始值是 {sum} @layout sidebar:40 open:container
    vector<int> factors; //@ @guide {factors} @tts [next] factors 這個向量會把找到的因數一個個存進來 @layout sidebar:40 open:container
    for (int i = 1; i <= n; i++) {  //@ @guide {i} @tts [next] 開始從 1 到 {n} 逐一檢查每個數字 | @2 [next] 這一輪檢查完了，看看還有沒有下一個數字 @layout sidebar:40 open:container
        if (n % i == 0) {  //@ @guide {i} @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 這個條件已經判斷過，繼續看下一個 @layout sidebar:40 open:container
            sum += i;      //@ @guide {sum} {factors} @tts [next] {i} 是因數，把它加進 sum，同時存進 factors @layout sidebar:50 open:container
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 放進 factors 尾端 @layout sidebar:50 open:container
        }
    }
    return 0;           //@ @guide {sum} {factors} @tts [continue] 所有因數加起來總和是 {sum}，因數清單是 {factors} @layout sidebar:50 open:container close:locals
}