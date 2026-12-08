// 教案：泡沫排序（Bubble Sort）—— 相鄰兩個比一比，比錯順序就交換
//
// 核心動作只有一個：從左走到右，每次看相鄰兩格，前面比後面大就交換。
// 走完一輪，最大的數字一定會被「推」到最右邊；走 n 輪整個陣列就排好了。
// 陣列故意用 3 個數字，走一輪半就能看完一次交換、一次不交換、排序完成。
#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

void bubbleSort(vector<int>& arr) {
    int n = arr.size();         //@ @guide [初始化] n={n} @tts [next] 先把陣列長度存進 n，這次要排 {n} 個數字 @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數往右推 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container close:locals
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 個與第 {j+1} 個 @tts [next] 開始這一輪的相鄰比較 | @2 [next] 這一輪比完了，看還有沒有下一個相鄰 @layout sidebar:50 open:container close:locals
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]} 與 {arr[j+1]} 比大小 @tts [next] 第 {j} 個數字 {arr[j]} 跟第 {j+1} 個數字 {arr[j+1]} 比，誰大誰在前面？ @layout sidebar:50 open:container close:locals
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]} {arr[j+1]} 交換 @tts [next] {arr[j]} 比 {arr[j+1]} 大，順序反了，交換它們 @layout sidebar:50 open:container close:locals pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} @tts [next] 準備要排序的陣列，目前是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);    //@ @guide [呼叫圖#blue] bubbleSort(arr) @tts [step-in] 開始執行泡沫排序，進入 bubbleSort 函式 @layout sidebar:50 open:callgraph,container close:locals
    cout << "排序後：";   //@ @tts [next] 排序結束，回到 main，印出結果 @layout sidebar:40 open:container close:callgraph
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出排序後的陣列：{arr} @layout sidebar:40 open:container close:callgraph
    cout << endl;   //@ @tts [next] 換行，排序演示結束 @layout sidebar:40 open:container close:callgraph
    return 0;   //@ @tts [continue] 程式結束 @layout sidebar:40 open:container close:callgraph
}