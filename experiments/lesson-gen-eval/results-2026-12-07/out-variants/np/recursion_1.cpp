// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {  //@ @guide [終止條件#red] n={n} @tts [next] 進入 fib({n})，n 小於等於 1，這是終止條件，直接回傳 {n} | @2 [next] 再次進入終止條件，n={n}，直接回傳 {n} @layout sidebar:50 open:callgraph close:container
        result = n;  //@ @guide result={n} @tts [next] 把 {n} 存進 result，準備回傳 @layout sidebar:50 open:callgraph close:container
        return result;  //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result}，這層遞迴結束 @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] 檢查 memo[{n}]，已經算過了，直接查表回傳 {memo[n]} | @2 [next] 再次命中查表，n={n}，直接回傳 {memo[n]} @layout sidebar:50 open:callgraph close:container
        result = memo[n];  //@ @guide result={memo[n]} @tts [next] 把查表得到的 {memo[n]} 存進 result @layout sidebar:50 open:callgraph close:container
        return result;  //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，這層遞迴結束 @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#green] n={n} 呼叫 fib({n-1}) @tts [step-in] 這裡呼叫 fib({n-1})，先往左邊的子問題深入 | @2 [step-in] 再次進入 fib({n})，呼叫 fib({n-1}) @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#green] n={n} 呼叫 fib({n-2}) @tts [step-in] 左邊算完了，現在呼叫 fib({n-2}) | @2 [step-in] 再次進入 fib({n})，呼叫 fib({n-2}) @layout sidebar:50 open:callgraph close:container
    result = a + b;  //@ @guide result={a}+{b}={result} @tts [next] 兩個子問題的答案相加，result = {a} + {b} = {result} @layout sidebar:50 open:callgraph close:container
    memo[n] = result;  //@ @guide memo[{n}]={result} @tts [next] 把算好的 {result} 存進 memo[{n}]，以後直接查表 @layout sidebar:50 open:callgraph close:container
    return result;  //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result}，這層遞迴結束 @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] fib(6) @tts [step-in] 從 main 呼叫 fib(6)，開始遞迴計算 | @2 [next] 遞迴全部結束，回到 main，fib(6) 的答案是 {total} @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;  //@ @guide total={total} @tts [next] 印出最終答案 {total} @layout sidebar:50 open:callgraph close:container
    return 0;  //@ @guide @tts [next] 程式結束 @layout sidebar:50 open:callgraph close:container
}