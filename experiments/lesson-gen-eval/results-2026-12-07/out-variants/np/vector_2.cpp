#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [初始化#blue] n={n} @tts [next] 先把陣列長度存進 n，目前 n 等於 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪排序 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 個與第 {j+1} 個 @tts [next] 開始比較相鄰兩格，目前 j={j} | @2 [next] 這一格比較完了，看還有沒有下一格 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} {arr[j+1]:lime} 相鄰兩格比大小 @tts [next] 第 {j} 個數字 {arr[j]} 跟第 {j+1} 個數字 {arr[j+1]} 比，前面比後面大嗎 | @2 [next] 比完這一組，繼續看下一組 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} 交換兩格 @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換順序 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 準備要排序的陣列，目前內容是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);   //@ @guide [呼叫 bubbleSort#blue] @tts [step-in] 現在呼叫 bubbleSort，進去看排序過程 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @guide @tts [next] 排序結束，回到 main，準備印出結果 @layout sidebar:40 open:callgraph
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出排序後的陣列：{arr} @layout sidebar:40 open:container
    cout << endl;   //@ @guide @tts [next] 換行，結束 @layout sidebar:40 open:container
    return 0;   //@ @guide @tts [continue] 程式結束 @layout sidebar:40 open:container
}