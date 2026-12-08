// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;                 //@ @guide [fib 入口#blue] n={n} @tts [step-in] 進入 fib，n={n} @layout sidebar:50 open:callgraph,container close:locals
    if (n <= 1) {               //@ @guide [終止條件#red] n={n} @tts [next] n={n}，小於等於 1，直接回傳 @layout sidebar:50 open:callgraph,container close:locals
        result = n;             //@ @guide [base case 賦值] result={n} @tts [next] 結果是 {n} @layout sidebar:50 open:callgraph,container close:locals
        return result;          //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }                           //@ @guide [函式右大括號] n={n} @tts [next] 回到條件判斷，n={n} @layout sidebar:50 open:callgraph,container close:locals
    if (memo[n] >= 0) {         //@ @guide [查表命中？] n={n} memo[n]={memo[n]} @tts [next] 檢查 memo[{n}]，目前是 {memo[n]} @layout sidebar:50 open:callgraph,container close:locals
        result = memo[n];       //@ @guide [查表命中賦值] result={memo[n]} @tts [next] 查表命中，直接回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
        return result;          //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
    }                           //@ @guide [函式右大括號] n={n} @tts [next] 查表沒命中，繼續往下算，n={n} @layout sidebar:50 open:callgraph,container close:locals
    int a = fib(n - 1);         //@ @guide [左子問題呼叫] n={n} @tts [step-in] 呼叫左邊的子問題 fib({n-1}) @layout sidebar:50 open:callgraph,container close:locals
    int b = fib(n - 2);         //@ @guide [右子問題呼叫] n={n} @tts [step-in] 呼叫右邊的子問題 fib({n-2}) @layout sidebar:50 open:callgraph,container close:locals
    result = a + b;             //@ @guide [合併結果] result={result} @tts [next] 兩邊都算完了，result = {a} + {b} = {result} @layout sidebar:50 open:callgraph,container close:locals
    memo[n] = result;           //@ @guide [寫進記憶表] memo[{n}]={result} @tts [next] 把結果 {result} 寫進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph,container close:locals
    return result;              //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph,container close:locals
}                               //@ @guide [fib 結束] n={n} @tts [next] fib({n}) 結束，回到上一層 @layout sidebar:50 open:callgraph,container close:locals
int main() {
    int total = fib(6);         //@ @guide [main 呼叫 fib(6)] @tts [step-in] 從 main 呼叫 fib(6) @layout sidebar:50 open:callgraph,container close:locals
    std::cout << total << std::endl;  //@ @guide [輸出答案] total={total} @tts [next] 最終答案是 {total} @layout sidebar:60 open:watch_table close:container,callgraph
    return 0;                   //@ @guide [main 結束] @tts [continue] 程式結束 @layout sidebar:60 open:watch_table close:container,callgraph
}