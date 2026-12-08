#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過  //@ @guide {memo} @tts [next] 建立記憶表 memo，長度 7，全部初始化為 -1，代表還沒算過 @layout sidebar:50 open:container,callgraph close:locals

int fib(int n) {
    int result;  //@ @guide [遞迴入口#blue] n={n} result={result} @tts [step-in] 進入 fib，n={n}，result 還沒賦值 @layout sidebar:50 open:callgraph,container
    if (n <= 1) {
        result = n;  //@ @guide [base case#green] n={n} result={result} @tts [next] n 小於等於 1，這是 base case，直接回傳 n，result={result} @layout sidebar:50 open:callgraph,container
        return result;  //@ @guide [回傳#green] 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result}，這是 base case 的結果 @layout sidebar:50 open:callgraph,container
    }
    if (memo[n] >= 0) {
        result = memo[n];  //@ @guide [查表命中#orange] n={n} memo[n]={memo[n]} result={result} @tts [next] memo[{n}] 已經算過了，直接查表，result={result} @layout sidebar:50 open:callgraph,container
        return result;  //@ @guide [回傳#green] 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，這是從記憶表查來的值 @layout sidebar:50 open:callgraph,container
    }
    int a = fib(n - 1);  //@ @guide [左子問題#blue] n={n} a={a} @tts [step-in] 先算左邊的子問題 fib({n-1})，把結果存在 a @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);  //@ @guide [右子問題#blue] n={n} b={b} @tts [step-in] 再算右邊的子問題 fib({n-2})，把結果存在 b @layout sidebar:50 open:callgraph,container
    result = a + b;  //@ @guide [合併#green] n={n} a={a} b={b} result={result} @tts [next] 兩個子問題的答案相加，result={a}+{b}={result} @layout sidebar:50 open:callgraph,container
    memo[n] = result;  //@ @guide [寫回記憶表#orange] n={n} memo[n]={memo[n]} result={result} @tts [next] 把結果寫回 memo[{n}]，以後查表就不用重算 @layout sidebar:50 open:callgraph,container
    return result;  //@ @guide [回傳#green] 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result}，由來是 {a} + {b} @layout sidebar:50 open:callgraph,container
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] total={total} @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴 @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;  //@ @guide [輸出結果#green] total={total} @tts [next] 印出最終答案 total={total} @layout sidebar:50 open:callgraph,container
    return 0;  //@ @guide [程式結束#green] total={total} @tts [continue] 程式執行完畢 @layout sidebar:50 open:callgraph,container
}