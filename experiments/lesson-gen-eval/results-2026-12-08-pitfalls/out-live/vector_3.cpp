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
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度存進 n，這裡 n={n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 與第 {j+1} 格 @tts [next] 開始比較第 {j} 與第 {j+1} 格 | @2 [next] 這一輪比較結束，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} {arr[j+1]:lime} 相鄰兩格比大小 @tts [next] 比較第 {j} 格 {arr[j]} 與第 {j+1} 格 {arr[j+1]}，前面比較大嗎 | @2 [next] 第 {j} 與第 {j+1} 格比完，繼續往右 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} 交換兩格 @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換兩格 | @2 [next] 這兩格不用交換，繼續 @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};    //@ @guide {arr} @tts [next] 準備陣列，目前內容是 {arr} @layout sidebar:50 open:container close:locals
    bubbleSort(arr);                //@ @guide [排序中#blue] @tts [step-in] 開始泡沫排序，進入 bubbleSort @layout sidebar:50 open:callgraph,container
    cout << "排序後：";             //@ @tts [next] 排序結束，回到 main，開始印出結果 @layout sidebar:40 open:container
    for (int x : arr) cout << x << " ";   //@ @guide {arr} @tts [next] 印出陣列內容：{arr} @layout sidebar:40 open:container
    cout << endl;                   //@ @tts [next] 換行，排序演示結束 @layout sidebar:40 open:container
    return 0;                       //@ @tts [continue] 程式結束 @layout sidebar:40 open:container
}