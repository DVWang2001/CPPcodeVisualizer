#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [base case#green] n={n} @tts [next] n 小於等於 1，這是 base case，直接回傳 n={n} | @2 [next] 再次進入 base case，n={n} @layout sidebar:50 open:callgraph,container
        result = n;  //@ @guide result={n} @tts [next] 把 n={n} 存進 result @layout sidebar:50 open:callgraph,container
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container
    }
    if (memo[n] >= 0) {  //@ @guide memo[{n}]={memo[n]} @tts [next] 檢查 memo[{n}]，已經算過了嗎？目前 memo[{n}]={memo[n]} | @2 [next] 再次檢查 memo[{n}]={memo[n]}，已經算過，直接查表 @layout sidebar:50 open:callgraph,container
        result = memo[n];  //@ @guide result={result} @tts [next] 直接從查表，把 memo[{n}]={memo[n]} 存進 result @layout sidebar:50 open:callgraph,container
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，來自記憶表 @layout sidebar:50 open:callgraph,container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#blue] n={n} 呼叫 fib({n-1}) @tts [step-in] 先算左邊子問題 fib({n-1}) | @2 [step-in] 再次進入 fib({n})，左邊子問題 fib({n-1}) @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#blue] n={n} 呼叫 fib({n-2}) @tts [step-in] 再算右邊子問題 fib({n-2}) | @2 [step-in] 再次進入 fib({n})，右邊子問題 fib({n-2}) @layout sidebar:50 open:callgraph,container
    result = a + b;  //@ @guide result={result} @tts [next] 把兩邊結果相加，result={a}+{b}={result} | @2 [next] 再次進入 fib({n})，result={a}+{b}={result} @layout sidebar:50 open:callgraph,container
    memo[n] = result;  //@ @guide memo[{n}]={result} @tts [next] 把結果 memo[{n}]={result} 存進記憶表 | @2 [next] 再次進入 fib({n})，把結果 memo[{n}]={result} 存進記憶表 @layout sidebar:50 open:callgraph,container
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} | @2 [next] 再次進入 fib({n})，回傳 {result} @layout sidebar:50 open:callgraph,container
}
int main() {
    int total = fib(6);  //@ @guide [main#red] total={total} @tts [step-in] 從 main 呼叫 fib(6)，開始計算費氏數列 | @2 [next] 遞迴全部結束，回到 main，total={total} @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;  //@ @guide total={total} @tts [next] 印出答案 total={total} @layout sidebar:50 open:callgraph,container
    return 0;  //@ @guide @tts [next] 程式結束 @layout sidebar:50 open:callgraph,container
}