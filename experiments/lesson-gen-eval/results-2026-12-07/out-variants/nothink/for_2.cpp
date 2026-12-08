#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;         //@ @guide n={n} @tts [next] 我們先把 n 設為 12，這就是要找因數的數字 @layout sidebar:50 open:container close:locals
    int sum = 0;        //@ @guide sum={sum} @tts [next] sum 用來累加所有因數，初始值是 0 @layout sidebar:50 open:container close:locals
    vector<int> factors;  //@ @guide {factors} @tts [next] factors 這個向量會把找到的因數一個個存進去 @layout sidebar:50 open:container close:locals
    for (int i = 1; i <= n; i++) {  //@ @guide 外層迴圈：從 1 開始逐一檢查 @tts [next] 開始一個一個檢查，從 1 到 {n} | @2 [next] 這一輪檢查完了，看還有沒有下一個數字 @layout sidebar:50 open:container close:locals
        if (n % i == 0) {  //@ @guide 判斷：{n} 能不能被 {i} 整除 @tts [next] 檢查 {n} 除以 {i} 有沒有餘數 | @2 [next] 這個條件判斷完了，看要不要進去裡面 @layout sidebar:50 open:container close:locals
            sum += i;      //@ @guide sum={sum} @tts [next] {i} 是因數，把它加進 sum，現在 sum 變成 {sum} @layout sidebar:50 open:container close:locals
            factors.push_back(i);  //@ @guide {factors} @tts [next] 同時把 {i} 存進 factors 裡面 @layout sidebar:50 open:container close:locals
        }
    }
    return 0;           //@ @guide sum={sum} {factors} @tts [continue] 所有因數都找完了，總和是 {sum}，因數清單是 {factors}，程式結束 @layout sidebar:60 open:container close:locals
}