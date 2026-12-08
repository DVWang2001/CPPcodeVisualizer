// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;  //@ @guide [函式入口#blue] n={n} @tts [step-in] 進入 fib，n={n} @layout sidebar:50 open:callgraph,container
    if (n <= 1) {  //@ @guide [終止條件#red] n={n} @tts [next] n={n}，小於等於 1，直接回傳 n @layout sidebar:40 open:callgraph
        result = n;  //@ @guide [base case 賦值] result={n} @tts [next] 結果設為 {n}
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph
    }
    if (memo[n] >= 0) {  //@ @guide [記憶化命中] memo[{n}]={memo[n]} @tts [next] memo[{n}]={memo[n]}，已經算過，直接查表 @layout sidebar:45 open:container
        result = memo[n];  //@ @guide [查表賦值] result={result} @tts [next] 把查表結果 {result} 存進 result
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph
    }
    int a = fib(n - 1);  //@ @guide [左子問題] @tts [step-in] 先算左邊，fib({n-1}) @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);  //@ @guide [右子問題] @tts [step-in] 再算右邊，fib({n-2}) @layout sidebar:50 open:callgraph,container
    result = a + b;  //@ @guide [合併結果] a={a} b={b} result={result} @tts [next] 左邊 {a} 加右邊 {b}，結果 {result}
    memo[n] = result;  //@ @guide [寫回記憶表] memo[{n}]={result} @tts [next] 把 {result} 存進 memo[{n}]
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫] @tts [step-in] 從 main 呼叫 fib(6) @layout sidebar:50 open:callgraph
    std::cout << total << std::endl;  //@ @guide [輸出答案] total={total} @tts [next] 最終答案是 {total} @layout sidebar:40 open:callgraph
    return 0;  //@ @guide [程式結束] @tts [continue] 程式結束 @layout sidebar:30 close:container,callgraph
}