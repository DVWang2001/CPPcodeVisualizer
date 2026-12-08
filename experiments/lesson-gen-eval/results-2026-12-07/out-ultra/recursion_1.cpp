// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過 //@ @guide 全域記憶表 memo，初始皆為 -1（尚未計算） @tts [next] 宣告全域記憶表 memo，大小 7，全部初始化為 -1，代表還沒算過任何 fib(n) @layout sidebar:50 open:container,callgraph close:locals

int fib(int n) {
    int result;
    if (n <= 1) {
        result = n;  //@ @guide [基底情況#green] n={n} 回傳 {result} @tts [next] 基底情況：n={n} 直接回傳 {result} | @2 [next] 再次觸及基底情況，n={n} 回傳 {result} @layout sidebar:50 open:callgraph
        return result;
    }
    if (memo[n] >= 0) {
        result = memo[n];  //@ @guide [記憶命中#blue] n={n} 查表得到 {result} @tts [next] 記憶命中：memo[{n}] = {result}，直接回傳 | @2 [next] 再次命中，memo[{n}] = {result} @layout sidebar:50 open:callgraph
        return result;
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#orange] 計算 fib({n-1}) @tts [step-in] 遞迴呼叫 fib({n-1})，先算左邊子問題 | @2 [next] 左子問題 fib({n-1}) 算完回傳 @layout sidebar:55 open:callgraph,container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#orange] 計算 fib({n-2}) @tts [step-in] 遞迴呼叫 fib({n-2})，再算右邊子問題 | @2 [next] 右子問題 fib({n-2}) 算完回傳 @layout sidebar:55 open:callgraph,container
    result = a + b;  //@ @guide 合併結果：a={a} + b={b} = {result} @tts [next] 左右子問題結果相加：{a} + {b} = {result} @layout sidebar:50 open:container
    memo[n] = result;  //@ @guide 寫入記憶表：memo[{n}] = {result} @tts [next] 將結果 {result} 存入 memo[{n}]，下次直接查表 @layout sidebar:50 open:container
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result}，由 fib({n-1}) + fib({n-2}) 組成 | @2 [next] 回傳 {result} 給上一層 @layout sidebar:50 open:callgraph
}
int main() {
    int total = fib(6);  //@ @guide [主程式呼叫#red] 呼叫 fib(6) @tts [step-in] 從 main 出發，呼叫 fib(6) 開始遞迴 | @2 [next] 遞迴全部結束，總和 @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;  //@ @guide 輸出答案：{total} @tts [continue] 印出結果 {total}，程式結束 @layout sidebar:60 open:watch_table
    return 0;
}