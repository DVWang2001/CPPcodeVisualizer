// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;         //@ @guide [遞迴入口#blue] n={n} @tts [step-in] 進入 fib，目前 n 是 {n} | @2 [next] 再次進入 fib，n={n} @layout sidebar:50 open:callgraph,container
    if (n <= 1) {       //@ @guide [終止條件#red] n={n} @tts [next] n 等於 0 或 1 嗎？目前 n 是 {n} | @2 [continue] 已熟悉，跳過 @layout sidebar:40 open:callgraph
        result = n;     //@ @guide [base case#green] result={n} @tts [next] base case，直接回傳 n={n} @layout sidebar:40 open:callgraph
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:40 open:callgraph
    }
    if (memo[n] >= 0) { //@ @guide [查表命中#purple] memo[{n}]={memo[n]} @tts [next] 查表，memo[{n}] 已經算過了嗎？目前是 {memo[n]} | @2 [continue] 命中，直接查表，跳過 @layout sidebar:40 open:callgraph
        result = memo[n]; //@ @guide [查表命中#purple] result={memo[n]} @tts [next] 直接從 memo 取值，result={memo[n]} @layout sidebar:40 open:callgraph
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:40 open:callgraph
    }
    int a = fib(n - 1); //@ @guide [左子問題#blue] n={n} @tts [step-in] 先算左邊的子問題 fib({n-1}) | @2 [next] 左邊子問題 fib({n-1}) @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2); //@ @guide [右子問題#blue] n={n} @tts [step-in] 再算右邊的子問題 fib({n-2}) | @2 [next] 右邊子問題 fib({n-2}) @layout sidebar:50 open:callgraph,container
    result = a + b;     //@ @guide [合併結果] result={a}+{b}={result} @tts [next] 左邊 {a} 加右邊 {b}，結果是 {result} @layout sidebar:40 open:callgraph
    memo[n] = result;   //@ @guide [寫回 memo] memo[{n}]={result} @tts [next] 把結果寫進 memo[{n}]={result} @layout sidebar:40 open:container
    return result;      //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:40 open:callgraph
}
int main() {
    int total = fib(6); //@ @guide [main 呼叫#blue] n=6 @tts [next] 從 main 呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main，fib(6)={total} @layout sidebar:50 open:callgraph
    std::cout << total << std::endl; //@ @guide [輸出結果] total={total} @tts [next] 最終答案是 {total} @layout sidebar:40 open:callgraph
    return 0;           //@ @guide [程式結束] @tts [continue] 程式結束 @layout sidebar:40 open:callgraph
}