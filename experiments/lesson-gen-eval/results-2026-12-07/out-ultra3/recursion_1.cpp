// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過 //@ @guide 全域 memo 表，初始皆為 -1（未計算） @tts [next] 宣告全域 memo 表，大小 7，全部初始化為 -1 代表還沒算過 @layout sidebar:50 open:container close:locals

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [基底案例#green] n={n} 直接回傳 n @tts [next] 進入 fib，n={n}，n<=1 是基底案例，直接回傳 {n} | @2 [next] 再次進入基底案例，n={n}，回傳 {n} @layout sidebar:50 open:callgraph,container
        result = n;
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 基底案例回傳 {result} @layout sidebar:50 open:callgraph
    }
    if (memo[n] >= 0) {  //@ @guide [記憶化命中#blue] n={n} 查表得到 {memo[n]} @tts [next] n={n}，memo[{n}]={memo[n]} 已經算過，直接查表回傳 | @2 [next] 再次命中，n={n}，值={memo[n]} @layout sidebar:50 open:callgraph,container
        result = memo[n];
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 memo[{n}] @tts [next] 記憶化命中，回傳 {result} @layout sidebar:50 open:callgraph
    }
    int a = fib(n - 1);  //@ @guide [遞迴左邊#orange] 呼叫 fib({n-1}) @tts [step-in] 遞迴呼叫左邊子問題 fib({n-1}) @layout sidebar:55 open:callgraph,container
    int b = fib(n - 2);  //@ @guide [遞迴右邊#orange] 呼叫 fib({n-2}) @tts [step-in] 遞迴呼叫右邊子問題 fib({n-2}) @layout sidebar:55 open:callgraph,container
    result = a + b;  //@ @guide 左邊 {a} + 右邊 {b} = {result} @tts [next] 左邊回傳 {a}，右邊回傳 {b}，相加得到 {result} @layout sidebar:50 open:container
    memo[n] = result;  //@ @guide 寫入 memo[{n}] = {result} @tts [next] 將結果 {result} 存入 memo[{n}] 供下次查表 @layout sidebar:50 open:container
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳計算結果 {result} @layout sidebar:50 open:callgraph
}
int main() {
    int total = fib(6);  //@ @guide [主程式#red] 呼叫 fib(6) @tts [step-in] 從 main 出發，呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main， @layout sidebar:40 open:callgraph,container
    std::cout << total << std::endl;  //@ @guide 輸出答案 {total} @tts [continue] 印出費氏數列第 6 項的值 {total}，程式結束 @layout sidebar:60 open:watch_table
    return 0;
}