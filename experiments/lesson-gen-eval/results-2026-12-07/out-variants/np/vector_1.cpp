#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這次要排 {n} 個數字 @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide [外層迴圈#blue] i={i} @tts [next] 開始第 {i} 輪，把最大的數字推到最右邊 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide [內層迴圈#blue] j={j} @tts [next] 從左開始比，目前比到第 {j} 個與第 {j+1} 個 | @2 [next] 這一輪走完，看還有沒有下一個相鄰兩格 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} {arr[j+1]:orange} @tts [next] 比較第 {j} 個 {arr[j]} 與第 {j+1} 個 {arr[j+1]}，前面比後面大嗎 | @2 [next] 兩個數字比過了，繼續往右走 @layout pop:arr:orange
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} @tts [next] 前面比後面大，交換這兩個數字 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide [初始陣列#green] {arr} @tts [next] 準備要排序的陣列是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫泡沫排序#blue] {arr} @tts [step-in] 現在呼叫泡沫排序，把陣列傳進去 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @guide {arr} @tts [next] 排序結束，回到 main，準備印出結果 @layout sidebar:55 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出排序後的陣列 @layout sidebar:55 open:container
    cout << endl;   //@ @guide {arr} @tts [next] 換行，排序演示結束 @layout sidebar:55 open:container
    return 0;   //@ @guide {arr} @tts [continue] 程式結束 @layout sidebar:55 open:container
}