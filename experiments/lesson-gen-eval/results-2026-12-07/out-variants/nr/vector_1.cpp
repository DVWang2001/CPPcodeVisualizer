#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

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
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪排序 | @2 [next] 第 {i} 輪結束，看還有沒有下一輪 @layout sidebar:50 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 與第 {j+1} 格 @tts [next] 開始比較相鄰兩格 | @2 [next] 這一輪比完了，看還有沒有下一輪 @layout sidebar:50 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} {arr[j+1]:lime} 前面比後面大，要交換 @tts [next] 第 {j} 格是 {arr[j]}，第 {j+1} 格是 {arr[j+1]}，前面比後面大，要交換 | @2 [next] 前面比較小，不用交換 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} {arr[j+1]:lightblue} 交換完成 @tts [next] 交換兩格，現在第 {j} 格是 {arr[j]}，第 {j+1} 格是 {arr[j+1]} @layout pop:arr:lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 準備陣列，目前內容是 {arr} @layout sidebar:55 open:container
    bubbleSort(arr);  //@ @guide [呼叫 bubbleSort#blue] @tts [step-in] 開始呼叫泡沫排序 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @guide @tts [next] 排序結束，開始輸出結果 @layout sidebar:40 close:container
    for (int x : arr) cout << x << " ";  //@ @guide @tts [next] 逐格印出陣列內容 @layout sidebar:40 close:container
    cout << endl;  //@ @guide @tts [next] 換行 @layout sidebar:40 close:container
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:40 close:container
}