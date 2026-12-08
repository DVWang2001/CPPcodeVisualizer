#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [終止條件#red] n={n} @tts [next] n 小於等於 1，直接回傳 n 本身 @layout sidebar:50 open:callgraph close:container
        result = n;  //@ @guide result={n} @tts [next] 把 {n} 存進 result @layout sidebar:50 open:callgraph close:container
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] memo[{n}]={memo[n]} @tts [next] 查表，memo[{n}] 已經有值 {memo[n]}，直接回傳 @layout sidebar:50 open:callgraph close:container
        result = memo[n];  //@ @guide result={memo[n]} @tts [next] 把查表的值 {memo[n]} 存進 result @layout sidebar:50 open:callgraph close:container
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#blue] fib({n-1}) → {a} @tts [step-in] 呼叫 fib({n-1})，先算左邊的子問題 @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#blue] fib({n-2}) → {b} @tts [step-in] 呼叫 fib({n-2})，算右邊的子問題 @layout sidebar:50 open:callgraph close:container
    result = a + b;  //@ @guide result={a}+{b}={result} @tts [next] 把兩個子問題的答案加起來，result={a}+{b}={result} @layout sidebar:50 open:callgraph close:container
    memo[n] = result;  //@ @guide memo[{n}]={result} @tts [next] 把答案 {result} 存進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph close:container
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);  //@ @guide [主呼叫#green] fib(6) → {total} @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴 @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;  //@ @guide 答案：{total} @tts [next] 最終答案是 {total} @layout sidebar:50 open:callgraph close:container
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:50 open:callgraph close:container
}