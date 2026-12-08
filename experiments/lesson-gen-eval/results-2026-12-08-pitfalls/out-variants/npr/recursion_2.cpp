#include <iostream>
#include <vector>

// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;  //@ @guide [fib 入口#blue] n={n} memo={memo} @tts [next] 進入 fib，n={n}，先看看 memo 裡有沒有答案 @layout sidebar:50 open:callgraph,container close:locals
    if (n <= 1) {  //@ @guide [條件判斷 n≤1] n={n} @tts [next] 判斷 n 是否小於等於 1，目前 n={n} @layout sidebar:45 open:callgraph,container close:locals
        result = n;  //@ @guide [base case#green] n={n} result={result} @tts [next] n 小於等於 1，直接回傳 n，result={result} @layout sidebar:45 open:callgraph,container close:locals
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] base case 回傳 {result} @layout sidebar:45 open:callgraph,container close:locals
    }
    if (memo[n] >= 0) {  //@ @guide [條件判斷 memo[n]>=0] n={n} memo[n]={memo[n]} @tts [next] 判斷 memo[{n}] 是否已經有值，目前 memo[n]={memo[n]} @layout sidebar:45 open:callgraph,container close:locals
        result = memo[n];  //@ @guide [查表命中#orange] n={n} memo[n]={memo[n]} result={result} @tts [next] memo[n] 已經有值 {memo[n]}，直接查表，result={result} @layout sidebar:45 open:callgraph,container close:locals
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 查表回傳 {result} @layout sidebar:45 open:callgraph,container close:locals
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫 fib(n-1)#blue] n={n} memo={memo} @tts [step-in] 先算左邊子問題 fib({n-1}) @layout sidebar:50 open:callgraph,container close:locals
    int b = fib(n - 2);  //@ @guide [遞迴呼叫 fib(n-2)#blue] n={n} memo={memo} @tts [step-in] 再算右邊子問題 fib({n-2}) @layout sidebar:50 open:callgraph,container close:locals
    result = a + b;  //@ @guide [合併結果#green] n={n} a={a} b={b} result={result} @tts [next] 左邊 {a} 加右邊 {b}，result={result} @layout sidebar:45 open:callgraph,container close:locals
    memo[n] = result;  //@ @guide [寫進 memo#orange] n={n} memo[n]={result} memo={memo} @tts [next] 把 result={result} 存進 memo[{n}]，以後直接查表 @layout sidebar:45 open:callgraph,container close:locals
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] fib({n}) 算完，回傳 {result} @layout sidebar:45 open:callgraph,container close:locals
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫 fib(6)#blue] total={total} memo={memo} @tts [step-in] 從 main 呼叫 fib(6)，進入遞迴 @layout sidebar:50 open:callgraph,container close:locals
    std::cout << total << std::endl;  //@ @guide [輸出結果#green] total={total} @tts [next] 最終答案是 {total} @layout sidebar:40 open:callgraph,container close:locals
    return 0;  //@ @guide [程式結束#green] total={total} @tts [continue] 程式結束，答案 {total} @layout sidebar:40 open:callgraph,container close:locals
}