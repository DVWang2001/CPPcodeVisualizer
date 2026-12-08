#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 陣列長度是 {n}，我們要把最大的數推到最右邊 @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數推到最右邊 | @2 [next] 第 {i} 輪結束，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 與第 {j+1} 格 @tts [next] 開始比較相鄰兩格，第 {j} 與第 {j+1} 個 | @2 [next] 這一輪比較完了，看還有沒有下一組 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]} 與 {arr[j+1]} 比較 @tts [next] 第 {j} 個數字 {arr[j]} 比第 {j+1} 個數字 {arr[j+1]} 大嗎 | @2 [next] 比較完了，看下一組 @layout sidebar:55 open:container
                swap(arr[j], arr[j + 1]);   //@ @guide {arr} @tts [next] {arr[j]} 比較大，交換兩格 | @2 [next] 不需要交換，繼續往右 @layout sidebar:55 open:container pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} @tts [next] 陣列初始是 {arr}，我們來泡沫排序 @layout sidebar:55 open:container close:locals
    bubbleSort(arr);                //@ @guide [呼叫 bubbleSort#blue] @tts [step-in] 呼叫泡沫排序函式，進去看看 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";             //@ @tts [next] 排序結束，回到 main，開始輸出
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出排序後的結果：{arr} @layout sidebar:55 open:container
    cout << endl;                   //@ @tts [next] 換行
    return 0;                       //@ @guide 排序完成 @tts [continue] 泡沫排序結束，程式執行完畢 @layout sidebar:60 open:watch_table
}