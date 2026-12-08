#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [base case#green] n={n} @tts [next] 進入 fib({n})，n 小於等於 1，這是終止條件 | @2 [next] 又回到終止條件，n={n} @layout sidebar:50 open:callgraph,container close:locals
        result = n;  //@ @guide [base case#green] result={n} @tts [next] 結果就是 n 本身，result={result} @layout sidebar:50 open:callgraph,container close:locals
        return result;  //@ @guide [base case#green] 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }  //@ @guide [base case#green] n={n} @tts [next] 結束 if 區塊，繼續往下 @layout sidebar:50 open:callgraph,container close:locals
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] 檢查記憶表，memo[{n}]={memo[n]} | @2 [next] 再次命中，memo[{n}]={memo[n]} @layout sidebar:50 open:callgraph,container close:locals
        result = memo[n];  //@ @guide [查表命中#blue] result={result} @tts [next] 直接查表，result={result} @layout sidebar:50 open:callgraph,container close:locals
        return result;  //@ @guide [查表命中#blue] 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }  //@ @guide [查表命中#blue] n={n} @tts [next] 結束 if 區塊，繼續往下 @layout sidebar:50 open:callgraph,container close:locals
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] n={n} 呼叫 fib({n-1}) @tts [step-in] 先算左邊子問題 fib({n-1}) | @2 [step-in] 再次進入 fib({n})，算左邊 fib({n-1}) @layout sidebar:50 open:callgraph,container close:locals
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] n={n} 呼叫 fib({n-2}) @tts [step-in] 右邊子問題 fib({n-2}) 已經算過，直接查表 | @2 [step-in] 右邊 fib({n-2}) 直接查表 @layout sidebar:50 open:callgraph,container close:locals
    result = a + b;  //@ @guide [合併結果#orange] a={a} b={b} result={result} @tts [next] 左邊 {a} 加右邊 {b}，result={result} @layout sidebar:50 open:callgraph,container close:locals
    memo[n] = result;  //@ @guide [寫入記憶表#orange] memo[{n}]={result} @tts [next] 把結果寫進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph,container close:locals
    return result;  //@ @guide [合併結果#orange] 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
}  //@ @guide [fib 結束#red] n={n} @tts [next] fib({n}) 執行完畢，回到上一層 @layout sidebar:50 open:callgraph,container close:locals
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] total={total} @tts [next] 從 main 呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main，total={total} @layout sidebar:50 open:callgraph,container close:locals
    std::cout << total << std::endl;  //@ @guide [輸出結果#blue] total={total} @tts [next] 印出答案 {total} @layout sidebar:50 open:callgraph,container close:locals
    return 0;  //@ @guide [main 結束#blue] @tts [continue] 程式結束 @layout sidebar:50 open:callgraph,container close:locals
}