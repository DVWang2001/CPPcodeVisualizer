#include <iostream>
#include <vector>

// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {               //@ @guide [base case#green] n={n} @tts [next] 進入 fib，n 是 {n}。n 小於等於 1，這是 base case，直接回傳 n | @2 [next] 再次進入，n={n}，還是 base case，直接回傳 @layout sidebar:50 open:callgraph,container
        result = n;             //@ @guide result={n} @tts [next] 把 n 存進 result，準備回傳 @layout sidebar:50 open:callgraph,container
        return result;          //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] 回傳 {result}，這個遞迴層結束 @layout sidebar:50 open:callgraph,container
    }
    if (memo[n] >= 0) {         //@ @guide [查表命中#blue] memo[{n}]={memo[n]} @tts [next] n={n}，檢查 memo[{n}]，已經算過了，直接查表回傳 | @2 [next] 再次進入，memo[{n}]={memo[n]}，直接查表回傳 @layout sidebar:50 open:callgraph,container
        result = memo[n];       //@ @guide result={memo[n]} @tts [next] 把 memo[{n}] 的值 {memo[n]} 存進 result @layout sidebar:50 open:callgraph,container
        return result;          //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 回傳 {result}，這個遞迴層結束 @layout sidebar:50 open:callgraph,container
    }
    int a = fib(n - 1);         //@ @guide [遞迴呼叫#red] fib({n-1}) → a={a} @tts [step-in] 還沒算過 fib({n})，先算左邊的子問題 fib({n-1})，存進 a | @2 [step-in] 回到 fib({n})，左邊子問題已經算完，a={a} @layout sidebar:50 open:callgraph,container
    int b = fib(n - 2);         //@ @guide [遞迴呼叫#red] fib({n-2}) → b={b} @tts [step-in] 接著算右邊的子問題 fib({n-2})，存進 b | @2 [step-in] 右邊子問題也算完了，b={b} @layout sidebar:50 open:callgraph,container
    result = a + b;             //@ @guide result={a}+{b}={result} @tts [next] 兩個子問題的答案加起來，result={result} @layout sidebar:50 open:callgraph,container
    memo[n] = result;           //@ @guide memo[{n}]={result} @tts [next] 把算好的結果 {result} 存進 memo[{n}]，下次就不用重算 @layout sidebar:50 open:callgraph,container
    return result;              //@ @guide 回傳 {result} ← {a} + {b} @tts [next] 回傳 {result}，這個遞迴層結束 @layout sidebar:50 open:callgraph,container
}
int main() {
    int total = fib(6);         //@ @guide [main 呼叫#blue] fib(6) → total={total} @tts [step-in] 從 main 呼叫 fib(6)，進入遞迴 | @2 [next] 遞迴全部結束，回到 main，total={total} @layout sidebar:50 open:callgraph,container
    std::cout << total << std::endl;  //@ @guide total={total} @tts [next] 印出答案：{total} @layout sidebar:50 open:callgraph,container
    return 0;                   //@ @guide @tts [continue] 程式結束 @layout sidebar:50 open:callgraph,container
}