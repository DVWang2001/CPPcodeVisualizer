// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [base case#green] n={n} @tts [next] 進入 fib，n={n}。n 小於等於 1，直接回傳 n，不再遞迴 | @2 [next] 回程再次進入，n={n}，直接回傳 @layout sidebar:50 open:callgraph close:container
        result = n;  //@ @guide result = {result} @tts [next] 把 n 賦值給 result，result 現在等於 {result} @layout sidebar:50 open:callgraph close:container
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] n={n}，查看 memo[{n}]，已經算過了，直接回傳 {memo[n]}，不再往下展開 | @2 [next] 再次進入，n={n}，memo[{n}]={memo[n]}，直接查表 @layout sidebar:50 open:callgraph close:container
        result = memo[n];  //@ @guide result = {result} @tts [next] 把 memo[{n}]={memo[n]} 賦值給 result，result 現在等於 {result} @layout sidebar:50 open:callgraph close:container
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，來自記憶表 @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] n={n}，呼叫 fib({n-1}) @tts [step-in] 這裡呼叫 fib({n-1})，先往左邊的子問題深入 | @2 [step-in] 回程回到 fib({n})，左邊子問題已算完，繼續處理右邊 @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] n={n}，呼叫 fib({n-2}) @tts [step-in] 左邊算完了，現在呼叫 fib({n-2})，處理右邊的子問題 | @2 [step-in] 回程回到 fib({n})，右邊子問題也算完了 @layout sidebar:50 open:callgraph close:container
    result = a + b;  //@ @guide result = {result} @tts [next] 把 {a} + {b} 算出來，存進 result，現在 result 等於 {result} @layout sidebar:50 open:callgraph close:container
    memo[n] = result;  //@ @guide [記憶化#orange] memo[{n}] = {result} @tts [next] 把 fib({n})={result} 存進 memo[{n}]，以後查表就不用重算 @layout sidebar:50 open:callgraph close:container
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result}，由 {a} + {b} 組成 @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴計算 | @2 [next] 遞迴全部結束，回到 main， @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;  //@ @guide 答案 = {total} @tts [next] 最終答案是 {total} @layout sidebar:50 open:callgraph close:container
    return 0;  //@ @guide 程式結束 @tts [continue] 程式執行完畢 @layout sidebar:50 open:callgraph close:container
}