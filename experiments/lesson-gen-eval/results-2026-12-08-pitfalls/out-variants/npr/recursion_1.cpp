#include <iostream>
#include <vector>

// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [base case#green] n={n} @tts [next] 進入 fib({n})，n 小於等於 1，這是 base case，直接回傳 {n} | @2 [next] 再次進入 base case，n={n}，直接回傳 {n} @layout sidebar:50 open:callgraph,container close:locals
        result = n;  //@ @guide result={n} @tts [next] 把 {n} 存進 result @layout sidebar:50 open:callgraph,container close:locals
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }
    if (memo[n] >= 0) {  //@ @guide [查表#blue] memo[{n}]={memo[n]} @tts [next] 檢查 memo[{n}]，已經算過了，直接查表回傳 {memo[n]} | @2 [next] 再次進入 fib({n})，memo[{n}]={memo[n]}，直接查表回傳 {memo[n]} @layout sidebar:50 open:callgraph,container close:locals
        result = memo[n];  //@ @guide result={memo[n]} @tts [next] 把查表的值 {memo[n]} 存進 result @layout sidebar:50 open:callgraph,container close:locals
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] fib({n-1}) @tts [step-in] 算左邊子問題 fib({n-1}) @layout sidebar:50 open:callgraph,container close:locals
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] fib({n-2}) @tts [step-in] 算右邊子問題 fib({n-2}) @layout sidebar:50 open:callgraph,container close:locals
    result = a + b;  //@ @guide result={a}+{b}={result} @tts [next] 左邊 {a} 加右邊 {b}，結果是 {result} @layout sidebar:50 open:callgraph,container close:locals
    memo[n] = result;  //@ @guide memo[{n}]={result} @tts [next] 把 {result} 存進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph,container close:locals
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
}
int main() {
    int total = fib(6);  //@ @guide [main#blue] fib(6)={total} @tts [step-in] 從 main 呼叫 fib(6)，進入遞迴 | @2 [next] 遞迴全部結束，回到 main，fib(6)={total} @layout sidebar:50 open:callgraph,container close:locals
    std::cout << total << std::endl;  //@ @guide total={total} @tts [next] 輸出答案 {total} @layout sidebar:50 open:callgraph,container close:locals
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:50 open:callgraph,container close:locals
}