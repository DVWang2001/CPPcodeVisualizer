// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過 //@ @guide 全域備忘錄 memo，大小 7，初始 -1 代表尚未計算 @tts [next] 宣告全域備忘錄 memo，大小 7，全部初始化為 -1，表示還沒算過任何 fib 值 @layout sidebar:50 open:container,callgraph close:locals

int fib(int n) {
    int result; //@ @guide [fib 入口#blue] n={n} @tts [next] 進入 fib，n={n} | @2 [next] 再次進入 fib，n={n} @layout sidebar:55 open:callgraph,container
    if (n <= 1) { //@ @guide [基底案例#green] n={n} @tts [next] n={n} 符合基底案例 n<=1，直接回傳 n | @2 [next] 基底案例 n={n} @layout sidebar:50 open:callgraph
        result = n; //@ @guide result={result} @tts [next] 基底案例，result 設為 {result} @layout sidebar:50 open:callgraph
        return result; //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result} @layout sidebar:50 open:callgraph
    }
    if (memo[n] >= 0) { //@ @guide [記憶化命中#orange] n={n} memo[n]={memo[n]} @tts [next] memo[{n}] = {memo[n]} 已經算過，直接查表回傳 | @2 [next] 命中 memo[{n}] = {memo[n]} @layout sidebar:55 open:container,callgraph
        result = memo[n]; //@ @guide result={result} @tts [next] 從 memo 取得 result={result} @layout sidebar:55 open:container,callgraph
        return result; //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result} @layout sidebar:55 open:container,callgraph
    }
    int a = fib(n - 1); //@ @guide [遞迴左邊#blue] 呼叫 fib({n}-1) @tts [step-in] 遞迴呼叫 fib({n}-1) 計算左邊子問題 @layout sidebar:55 open:callgraph,container
    int b = fib(n - 2); //@ @guide [遞迴右邊#blue] 呼叫 fib({n}-2) @tts [step-in] 遞迴呼叫 fib({n}-2) 計算右邊子問題 @layout sidebar:55 open:callgraph,container
    result = a + b; //@ @guide a={a} b={b} result={result} @tts [next] 左邊 a={a} 加右邊 b={b}，result={result} @layout sidebar:55 open:container,callgraph
    memo[n] = result; //@ @guide memo[{n}]={memo[n]} 寫入備忘錄 @tts [next] 將 result={result} 存入 memo[{n}] @layout sidebar:55 open:container,callgraph
    return result; //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result} @layout sidebar:55 open:callgraph,container
}
int main() {
    int total = fib(6); //@ @guide [main 呼叫#red] 呼叫 fib(6) @tts [step-in] 從 main 出發，呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main， @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl; //@ @guide 輸出 total={total} @tts [continue] 印出答案 {total} @layout sidebar:60 open:watch_table
    return 0;
}