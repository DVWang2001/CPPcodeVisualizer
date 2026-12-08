// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [base case#green] n={n} @tts [next] 進入 fib，n={n}。n 小於等於 1，直接回傳 n，不再往下遞迴 | @2 [next] 又回到 base case，n={n}，直接回傳 @layout sidebar:50 open:callgraph,container close:locals
        result = n;  //@ @guide [base case#green] result={result} @tts [next] 把 result 設為 n={n}，準備回傳 | @2 [next] result={result}，準備回傳 @layout sidebar:50 open:callgraph,container close:locals
        return result;  //@ @guide [base case#green] 回傳 {result} ← base case (n≤1) @tts [next] base case，回傳 {result} | @2 [next] base case，回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] n={n}，檢查 memo[n]={memo[n]}。大於等於 0，代表算過了，直接查表回傳，不再展開 | @2 [next] n={n}，memo[n]={memo[n]}，查表命中，直接回傳 | @3 [next] n={n}，memo[n]={memo[n]}，查表命中，直接回傳 @layout sidebar:50 open:callgraph,container close:locals
        result = memo[n];  //@ @guide [查表命中#blue] result={result} @tts [next] 把 memo[n]={memo[n]} 存進 result，準備回傳 | @2 [next] result={result}，準備回傳 | @3 [next] result={result}，準備回傳 @layout sidebar:50 open:callgraph,container close:locals
        return result;  //@ @guide [查表命中#blue] 回傳 {result} ← 直接查記憶表 @tts [next] 查表命中，回傳 {result} | @2 [next] 查表命中，回傳 {result} | @3 [next] 查表命中，回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] n={n}，呼叫 fib({n-1})，結果存入 a @tts [step-in] n={n}，還沒算過，開始遞迴呼叫 fib({n-1})，先算左邊的子問題 | @2 [step-in] n={n}，呼叫 fib({n-1})，結果存入 a | @3 [step-in] n={n}，呼叫 fib({n-1})，結果存入 a @layout sidebar:50 open:callgraph,container close:locals
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] n={n}，呼叫 fib({n-2})，結果存入 b @tts [step-in] 左邊算完了，a={a}，現在呼叫 fib({n-2})，算右邊的子問題 | @2 [step-in] n={n}，呼叫 fib({n-2})，結果存入 b | @3 [step-in] n={n}，呼叫 fib({n-2})，結果存入 b @layout sidebar:50 open:callgraph,container close:locals
    result = a + b;  //@ @guide [合併結果] n={n}，a={a}，b={b}，result={result} @tts [next] 左邊 {a} 加右邊 {b}，result={result} | @2 [next] 左邊 {a} 加右邊 {b}，result={result} | @3 [next] 左邊 {a} 加右邊 {b}，result={result} @layout sidebar:50 open:callgraph,container close:locals
    memo[n] = result;  //@ @guide [寫入記憶表] memo[{n}]={memo[n]} @tts [next] 把 result={result} 寫進 memo[{n}]，以後查表就不用再算一次 | @2 [next] 把 result={result} 寫進 memo[{n}]，以後查表就不用再算一次 | @3 [next] 把 result={result} 寫進 memo[{n}]，以後查表就不用再算一次 @layout sidebar:50 open:callgraph,container close:locals
    return result;  //@ @guide [回傳] 回傳 {result} ← {a} + {b} @tts [next] fib({n}) 算完了，回傳 {result} | @2 [next] fib({n}) 算完了，回傳 {result} | @3 [next] fib({n}) 算完了，回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴 + 記憶化計算 @layout sidebar:50 open:callgraph,container close:locals
    std::cout << total << std::endl;  //@ @guide [輸出結果] total={total} @tts [next] 印出答案：{total} @layout sidebar:50 open:callgraph,container close:locals
    return 0;  //@ @guide [程式結束] @tts [continue] 程式結束，答案是 {total} @layout sidebar:50 open:callgraph,container close:locals
}