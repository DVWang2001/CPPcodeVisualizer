// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {        //@ @guide [base case#green] n={n} @tts [next] 進入 fib({n})，n 小於等於 1，這是 base case，直接回傳 {n} | @2 [next] 再次進入，n={n}，還是 base case @layout sidebar:50 open:callgraph,container bst:memo
        result = n;      //@ @guide result={n} @tts [next] 把 {n} 存進 result @layout sidebar:50 open:callgraph,container bst:memo
        return result;   //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container bst:memo
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] n={n}，查看 memo[{n}]，已經算過了，直接回傳 {memo[n]} | @2 [next] 再次進入，n={n}，查表命中，回傳 {memo[n]} @layout sidebar:50 open:callgraph,container bst:memo
        result = memo[n];//@ @guide result={memo[n]} @tts [next] 把查表結果 {memo[n]} 存進 result @layout sidebar:50 open:callgraph,container bst:memo
        return result;   //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container bst:memo
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] n={n} @tts [step-in] n={n}，沒查到，先呼叫 fib({n-1}) 算左邊子問題 | @2 [step-in] 再次進入，n={n}，呼叫 fib({n-1}) @layout sidebar:50 open:callgraph,container bst:memo
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] n={n} @tts [step-in] 左邊算完了，現在呼叫 fib({n-2}) 算右邊子問題 | @2 [step-in] 再次進入，n={n}，呼叫 fib({n-2}) @layout sidebar:50 open:callgraph,container bst:memo
    result = a + b;      //@ @guide result={a}+{b}={result} @tts [next] 左邊 {a} 加右邊 {b}，結果是 {result} | @2 [next] 再次進入，n={n}，結果 {result} @layout sidebar:50 open:callgraph,container bst:memo
    memo[n] = result;    //@ @guide memo[{n}]={result} @tts [next] 把 {result} 存進 memo[{n}]，以後直接查表 | @2 [next] 再次進入，n={n}，memo[{n}]={result} @layout sidebar:50 open:callgraph,container bst:memo
    return result;       //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} | @2 [next] 再次進入，n={n}，回傳 {result} @layout sidebar:50 open:callgraph,container bst:memo
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] @tts [step-in] 從 main 呼叫 fib(6)，開始算費氏數列 | @2 [next] 遞迴全部結束，回到 main， @layout sidebar:50 open:callgraph,container bst:memo
    std::cout << total << std::endl;  //@ @guide total={total} @tts [next] 輸出答案 {total} @layout sidebar:50 open:callgraph,container bst:memo
    return 0;            //@ @guide 程式結束 @tts [continue] 程式結束 @layout sidebar:50 open:callgraph,container bst:memo
}