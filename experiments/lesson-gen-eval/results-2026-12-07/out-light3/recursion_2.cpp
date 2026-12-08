// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {
        result = n;
        return result;      //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 當 n 為 0 或 1 時直接回傳 n @layout sidebar:50 open:container close:locals
    }
    if (memo[n] >= 0) {
        result = memo[n];
        return result;      //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 直接查 memo 表，已算過 {memo[n]} @layout sidebar:50 open:container close:locals
    }
    int a = fib(n - 1);     //@ @guide [遞迴呼叫#blue] @tts [step-in] 遞迴呼叫 fib(n-1)，n={n} @layout sidebar:55 open:container,callgraph close:locals
    int b = fib(n - 2);     //@ @guide [遞迴呼叫#red] @tts [step-in] 遞迴呼叫 fib(n-2)，n={n} @layout sidebar:55 open:container,callgraph close:locals
    result = a + b;         //@ @guide 回傳 {result} ← {a} + {b} @tts [next] {a} 加 {b} 等於 {result} @layout sidebar:50 open:container close:locals
    memo[n] = result;       //@ @guide 更新 memo[{n}] 為 {result} @tts [next] 記憶化，把 {result} 存進 memo[{n}] @layout sidebar:50 open:container close:locals
    return result;          //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳結果 {result} @layout sidebar:40 open:callgraph close:locals
}
int main() {
    int total = fib(6);     //@ @guide [主程式入口#green] {total} @tts [next] 主程式呼叫 fib(6) @layout sidebar:50 open:container,callgraph close:locals
    std::cout << total << std::endl;  //@ @tts [next] 輸出結果 {total} @layout sidebar:0 close:container,callgraph
    return 0;               //@ @tts [continue] 主程式結束 @layout sidebar:0 close:container,callgraph
}