// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過   //@ @guide {memo} @tts [next] 記憶表初始化完成，全部設為 -1，代表還沒算過任何 fib(n) @layout sidebar:55 open:container close:locals

int fib(int n) {
    int result;   //@ @guide [遞迴入口#blue] n={n} @tts [next] 進入 fib({n})，先看看記憶表裡有沒有答案 @layout sidebar:50 open:callgraph,container
    if (n <= 1) {   //@ @guide [終止條件#red] n={n} @tts [next] n 小於等於 1，這是 base case，直接回傳 n 本身 @layout sidebar:40 open:callgraph
        result = n;   //@ @guide [base case#green] 回傳 {result} ← base case (n≤1) @tts [next] base case，回傳 {result} @layout sidebar:40 open:callgraph
        return result;   //@ @guide [回傳#green] 回傳 {result} ← base case (n≤1) @tts [next] fib({n}) 回傳 {result} @layout sidebar:40 open:callgraph
    }
    if (memo[n] >= 0) {   //@ @guide [記憶化命中#orange] memo[{n}]={memo[n]} @tts [next] 記憶表裡已經有 fib({n}) 的答案，直接查表 @layout sidebar:45 open:container
        result = memo[n];   //@ @guide [查表#green] 回傳 {result} ← 直接查記憶表 @tts [next] 從記憶表讀出 fib({n}) = {result} @layout sidebar:45 open:container
        return result;   //@ @guide [回傳#green] 回傳 {result} ← 直接查記憶表 @tts [next] fib({n}) 回傳 {result} @layout sidebar:45 open:container
    }
    int a = fib(n - 1);   //@ @guide [遞迴呼叫#blue] fib({n-1}) @tts [step-in] 先算左邊的子問題 fib({n-1}) @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);   //@ @guide [遞迴呼叫#blue] fib({n-2}) @tts [step-in] 左邊算完了，再算右邊的子問題 fib({n-2}) @layout sidebar:50 open:callgraph,container
    result = a + b;   //@ @guide [合併結果#green] 回傳 {result} ← {a} + {b} @tts [next] 兩邊子問題都有答案了，{a} 加上 {b}，fib({n}) = {result} @layout sidebar:45 open:callgraph,container
    memo[n] = result;   //@ @guide [寫進記憶表#green] memo[{n}]={memo[n]} @tts [next] 把 fib({n}) = {result} 寫進記憶表，以後直接查表 @layout sidebar:50 open:container
    return result;   //@ @guide [回傳#green] 回傳 {result} ← {a} + {b} @tts [next] fib({n}) 回傳 {result} @layout sidebar:45 open:callgraph,container
}
int main() {
    int total = fib(6);   //@ @guide [main 呼叫#blue] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴 @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;   //@ @guide [輸出結果#green] total={total} @tts [next] 最終答案 fib(6) = {total} @layout sidebar:40 open:callgraph
    return 0;   //@ @guide [程式結束#green] @tts [continue] 程式執行完畢 @layout sidebar:40 open:callgraph
}