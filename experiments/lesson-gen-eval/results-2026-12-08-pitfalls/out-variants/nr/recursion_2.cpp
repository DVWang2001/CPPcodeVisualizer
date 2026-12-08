#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {      //@ @guide [終止條件#red] n={n} @tts [next] 進入 fib，n 是 {n}。n 小於等於 1，直接回傳 n，不再往下遞迴 | @2 [next] 再次進入，n={n}，同樣直接回傳 @layout sidebar:50 open:callgraph close:container
        result = n;   //@ @guide [賦值] result={result} @tts [next] 把 n 賦值給 result，result={result} @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide [回傳#green] 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result}，這是 base case @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {   //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] n 是 {n}，查 memo 表，memo[n] 是 {memo[n]}，大於等於 0，表示算過了 | @2 [next] 再次進入，n={n}，memo[n]={memo[n]}，直接查表 @layout sidebar:50 open:callgraph close:container
        result = memo[n];   //@ @guide [賦值] result={result} @tts [next] 把 memo[{n}] 賦值給 result，result={result} @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide [回傳#green] 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，這是直接查記憶表 @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);   //@ @guide [遞迴呼叫#blue] n={n} 呼叫 fib({n-1}) @tts [step-in] n 是 {n}，沒查到，先算左邊的子問題 fib({n-1}) | @2 [step-in] 再次進入，n={n}，算左邊子問題 fib({n-1}) @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);   //@ @guide [遞迴呼叫#blue] n={n} 呼叫 fib({n-2}) @tts [step-in] 左邊算完了，a 是 {a}，現在算右邊的子問題 fib({n-2}) | @2 [step-in] 再次進入，n={n}，算右邊子問題 fib({n-2}) @layout sidebar:50 open:callgraph close:container
    result = a + b;   //@ @guide [組合結果] n={n} a={a} b={b} result={result} @tts [next] 兩邊都算完了，a={a}，b={b}，相加得到 {result} @layout sidebar:50 open:callgraph close:container
    memo[n] = result;   //@ @guide [寫回 memo] n={n} memo[n]={result} @tts [next] 把 {result} 存進 memo[{n}]，以後查表就不用重算 @layout sidebar:50 open:callgraph close:container
    return result;   //@ @guide [回傳#green] 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result}，由來是 {a} + {b} @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);   //@ @guide [main 呼叫] total={total} @tts [next] 從 main 出發，呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main，total={total} @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;   //@ @guide [輸出] total={total} @tts [next] 印出答案：{total} @layout sidebar:50 open:callgraph close:container
    return 0;   //@ @guide [程式結束] @tts [continue] 程式結束 @layout sidebar:50 open:callgraph close:container
}