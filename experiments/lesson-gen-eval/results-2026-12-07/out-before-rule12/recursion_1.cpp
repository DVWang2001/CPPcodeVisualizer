// 教案：費氏數列 top-down（遞迴 + 記憶化）——fib(6) 只會呼叫 11 次
// 沒有記憶時 fib(6) 要呼叫 25 次；有 memo 之後每個 n 只真正展開一次，其餘直接查表。
// 公式：呼叫次數 = 2n - 1（n = 6 → 11 次）。看呼叫樹：左邊一路往下算，右邊全是查表葉節點。
#include <iostream>
#include <vector>

std::vector<int> memo(7, -1);   // memo[n] ＝ fib(n)，-1 ＝ 還沒算過

int fib(int n) {
    int result;
    if (n <= 1) {        //@ @guide [base case#green] n={n} @tts [next] 進入 fib({n})，n 小於等於 1，這是 base case，直接回傳 {n} | @2 [next] 回程再次停在這裡，n={n}，直接回傳 {n} @layout sidebar:50 open:callgraph close:container
        result = n;      //@ @guide result={result} @tts [next] 把 {n} 存進 result，result={result} @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide 回傳 {result} ← base case (n≤1) @tts [next] base case 回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    if (memo[n] >= 0) {  //@ @guide [查表命中#blue] n={n} memo[n]={memo[n]} @tts [next] n={n}，查看 memo[{n}]，已經算過了，直接回傳 {memo[n]} | @2 [next] 回程再次停在這裡，n={n}，直接回傳 {memo[n]} @layout sidebar:50 open:callgraph close:container
        result = memo[n];//@ @guide result={result} @tts [next] 把 memo[{n}]={memo[n]} 存進 result，result={result} @layout sidebar:50 open:callgraph close:container
        return result;   //@ @guide 回傳 {result} ← 直接查記憶表 @tts [next] 查表命中，回傳 {result} @layout sidebar:50 open:callgraph close:container
    }
    int a = fib(n - 1);  //@ @guide [遞迴呼叫#red] n={n}，呼叫 fib({n-1}) @tts [step-in] n={n}，還沒算過，先呼叫 fib({n-1}) 往下算 | @2 [step-in] 回程再次停在這裡，n={n}，fib({n-1}) 已經算完 @layout sidebar:50 open:callgraph close:container
    int b = fib(n - 2);  //@ @guide [遞迴呼叫#red] n={n}，呼叫 fib({n-2}) @tts [step-in] n={n}，接著呼叫 fib({n-2}) 往下算 | @2 [step-in] 回程再次停在這裡，n={n}，fib({n-2}) 已經算完 @layout sidebar:50 open:callgraph close:container
    result = a + b;      //@ @guide [合併結果#orange] n={n}，a={a}，b={b}，result={result} @tts [next] n={n}，兩邊子問題都算好了，a={a}，b={b}，加起來 result={result} @layout sidebar:50 open:callgraph close:container
    memo[n] = result;    //@ @guide [寫回記憶表#orange] memo[{n}]={result} @tts [next] 把結果 {result} 存進 memo[{n}]，以後查表就不用重算 @layout sidebar:50 open:callgraph close:container
    return result;       //@ @guide 回傳 {result} ← {a} + {b} @tts [next] fib({n}) 算完，回傳 {result} @layout sidebar:50 open:callgraph close:container
}
int main() {
    int total = fib(6);  //@ @guide [main 呼叫#blue] fib(6) @tts [next] 從 main 出發，呼叫 fib(6) | @2 [next] 遞迴全部結束，回到 main，total={total} @layout sidebar:50 open:callgraph close:container
    std::cout << total << std::endl;  //@ @guide [輸出答案] total={total} @tts [next] 最終答案是 {total} @layout sidebar:50 open:callgraph close:container
    return 0;            //@ @guide [程式結束] @tts [continue] 程式結束 @layout sidebar:50 open:callgraph close:container
}