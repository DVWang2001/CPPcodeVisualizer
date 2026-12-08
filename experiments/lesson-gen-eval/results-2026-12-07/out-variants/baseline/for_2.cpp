#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n = 12;    //@ @guide n={n} @tts [next] 宣告 n，初始值是 {n} @layout sidebar:40 open:container
    int sum = 0;   //@ @guide sum={sum} @tts [next] 宣告 sum，初始值是 {sum}
    vector<int> factors;  //@ @guide {factors} @tts [next] 建立一個空的整數向量 factors @layout sidebar:55 open:container
    for (int i = 1; i <= n; i++) {  //@ @guide i={i} @tts [next] 開始 for 迴圈，i={i} | @2 [next] 回到條件判斷，i={i} @layout sidebar:50 open:container
        if (n % i == 0) {  //@ @guide i={i} @tts [next] 檢查 n 能否被 i 整除，i={i} | @2 [next] 繼續檢查下一個 i，i={i}
            sum += i;  //@ @guide sum={sum} @tts [next] 把 {i} 加進 sum，sum 變成 {sum}
            factors.push_back(i);  //@ @guide {factors} @tts [next] 把 {i} 放進 factors @layout sidebar:55 open:container
        }
    }
    return 0;  //@ @tts [next] 迴圈結束，回傳 0
}  //@ @tts [continue] main 執行完畢，程式結束 @layout sidebar:60 open:watch_table