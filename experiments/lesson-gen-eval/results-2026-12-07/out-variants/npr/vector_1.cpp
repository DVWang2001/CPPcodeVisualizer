#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這次要排 {n} 個數字 @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數往右推 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 與第 {j+1} 格 @tts [next] 開始比較相鄰兩格，第 {j} 格與第 {j+1} 格 | @2 [next] 這一輪走完了，看還有沒有下一組 @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {   //@ @guide {arr[j]:orange} 與 {arr[j+1]:lime} @tts [next] 第 {j} 格的 {arr[j]} 比第 {j+1} 格的 {arr[j+1]} 大嗎？ | @2 [next] 這組比完了，看下一組 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換它們 | @2 [next] 這組不需要交換，繼續下一組 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};   //@ @guide {arr} @tts [next] 準備要排序的陣列：{arr} @layout sidebar:55 open:container
    bubbleSort(arr);   //@ @guide [呼叫泡沫排序#red] {arr} @tts [step-in] 現在呼叫 bubbleSort，進去看排序過程 | @2 [next] 排序結束，回到 main @layout sidebar:50 open:callgraph,container
    cout << "排序後：";   //@ @tts [next] 排序完成，印出結果
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出每個元素：{arr} @layout sidebar:55 open:container
    cout << endl;   //@ @tts [next] 換行
    return 0;   //@ @tts [continue] 程式結束 @layout sidebar:60 open:watch_table
}