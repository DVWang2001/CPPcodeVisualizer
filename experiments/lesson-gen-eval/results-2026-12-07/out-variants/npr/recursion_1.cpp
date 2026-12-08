#include <iostream>
#include <vector>

// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;   //@ @guide [fib 入口#blue] n={n} @tts [step-in] 進入 fib，n={n} @layout sidebar:50 open:callgraph,container close:locals
    if (n <= 1) {   //@ @guide [終止條件#red] n={n} @tts [next] n={n}，小於等於 1，直接回傳 | @2 [next] 再次進入終止條件，n={n} @layout sidebar:40 open:callgraph
        result = n;   //@ @guide [base case 賦值#red] result={n} @tts [next] result 等於 {n} @layout sidebar:40 open:callgraph
        return result;   //@ @guide [回傳#green] 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:40 open:callgraph
    }
    if (memo[n] >= 0) {   //@ @guide [查表命中#orange] memo[{n}]={memo[n]} @tts [next] memo[{n}] 已經有值 {memo[n]}，直接查表 | @2 [next] 再次進入查表，memo[{n}]={memo[n]} @layout sidebar:40 open:callgraph
        result = memo[n];   //@ @guide [查表賦值#orange] result={memo[n]} @tts [next] 把 memo[{n}]={memo[n]} 存進 result @layout sidebar:40 open:callgraph
        return result;   //@ @guide [回傳#green] 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:40 open:callgraph
    }
    int a = fib(n - 1);   //@ @guide [左子問題#blue] n={n} @tts [step-in] 呼叫 fib({n-1})，算左邊的子問題 @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);   //@ @guide [右子問題#blue] n={n} @tts [step-in] 呼叫 fib({n-2})，算右邊的子問題 @layout sidebar:50 open:callgraph,container
    result = a + b;   //@ @guide [合併#green] result={a}+{b}={result} @tts [next] 左邊 {a} 加右邊 {b}，result={result} @layout sidebar:50 open:callgraph,container
    memo[n] = result;   //@ @guide [寫回 memo#orange] memo[{n}]={result} @tts [next] 把 result={result} 寫回 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph,container
    return result;   //@ @guide [回傳#green] 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container
}
int main() {
    int total = fib(6);   //@ @guide [main 呼叫#blue] n=6 @tts [step-in] 從 main 呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main，total={total} @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;   //@ @guide [輸出#green] total={total} @tts [next] 印出答案 {total} @layout sidebar:40 open:callgraph
    return 0;   //@ @guide [程式結束#green] @tts [continue] 程式結束 @layout sidebar:40 open:callgraph
}