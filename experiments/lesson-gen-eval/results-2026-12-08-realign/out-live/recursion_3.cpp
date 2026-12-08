// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過  //@ @guide {memo} @tts [next] 記憶表初始化完成，全部設為 -1，代表還沒算過 @layout sidebar:50 open:container,callgraph close:locals

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [遞迴入口#blue] n={n} @tts [step-in] 進入 fib，n={n} | @2 [next] 回程回來，n={n} @layout sidebar:50 open:callgraph,container
        result = n;  //@ @guide [base case#green] n={n} result={result} @tts [next] base case，n 小於等於 1，直接回傳 n={n} @layout sidebar:50 open:callgraph,container
        return result;  //@ @guide [回傳#green] 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#orange] n={n} memo[n]={memo[n]} @tts [next] 檢查 memo[{n}]，已經算過，直接查表回傳 {memo[n]} | @2 [next] 回程回來，memo[{n}]={memo[n]}，查表命中 @layout sidebar:50 open:callgraph,container
        result = memo[n];  //@ @guide [查表賦值#orange] n={n} result={result} @tts [next] 把查表到的值 {memo[n]} 存進 result @layout sidebar:50 open:callgraph,container
        return result;  //@ @guide [回傳#green] 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#blue] n={n} 呼叫 fib({n-1}) @tts [step-in] 遞迴呼叫 fib({n-1})，先算左邊的子問題 @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#blue] n={n} 呼叫 fib({n-2}) @tts [step-in] 遞迴呼叫 fib({n-2})，算右邊的子問題 @layout sidebar:50 open:callgraph,container
    result = a + b;  //@ @guide [合併結果#green] n={n} a={a} b={b} result={result} @tts [next] fib({n-1}) 回來了，a={a}；fib({n-2}) 回來了，b={b}；兩個子問題相加，result = {a} + {b} = {result} @layout sidebar:50 open:callgraph,container
    memo[n] = result;  //@ @guide [寫入記憶表#green] n={n} memo[n]={result} @tts [next] 把結果 {result} 存進 memo[{n}]，下次就不用重算 @layout sidebar:50 open:container,callgraph
    return result;  //@ @guide [回傳#green] 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] n=6 @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴 @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;  //@ @guide [輸出結果#green] total={total} @tts [next] fib(6) 回來了，total={total}；印出答案：{total} @layout sidebar:50 open:callgraph,container
    return 0;  //@ @guide [程式結束#green] @tts [continue] 程式結束 @layout sidebar:50 open:callgraph,container
}