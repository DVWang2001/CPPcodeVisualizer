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
    int n = arr.size();         //@ @guide [初始化#blue] n={n} @tts [next] 先把陣列長度存進 n，目前 n 是 {n} @layout sidebar:50 open:container close:locals
    for (int i = 0; i < n; i++) {  //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪，把最大的數推到最右邊 | @2 [next] 這一輪結束，看還有沒有下一輪 @layout sidebar:50 open:container close:locals
        for (int j = 0; j < n - i - 1; j++) {  //@ @guide 內層迴圈：從左到右比相鄰兩格 @tts [next] 開始這一輪的比較，從第 {j} 格開始 | @2 [next] 這一輪比完了，看還有沒有下一輪 @layout sidebar:50 open:container close:locals
            if (arr[j] > arr[j + 1]) {  //@ @guide 比較 {arr[j]} 與 {arr[j + 1]} @tts [next] 第 {j} 格和第 {j+1} 格，前面比後面大嗎？目前 {arr[j]} 與 {arr[j+1]} | @2 [next] 比較完了，看要不要交換 @layout sidebar:50 open:container close:locals
                swap(arr[j], arr[j + 1]);  //@ @guide 交換 {arr[j]} 與 {arr[j + 1]} @tts [next] {arr[j]} 比 {arr[j+1]} 大，交換順序 @layout sidebar:50 open:container close:locals pop:arr
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide 陣列初始內容：{arr} @tts [next] 準備要排序的陣列，目前內容是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);  //@ @guide 呼叫 bubbleSort(arr) @tts [step-in] 開始排序，進入 bubbleSort 函式看看內部怎麼運作 @layout sidebar:50 open:callgraph,container close:locals
    cout << "排序後：";  //@ @guide 排序完成 @tts [next] 排序結束，回到 main，準備印出結果 @layout sidebar:40 open:container close:locals
    for (int x : arr) cout << x << " ";  //@ @guide 最終結果：{arr} @tts [next] 印出排序後的陣列：{arr} @layout sidebar:40 open:container close:locals
    cout << endl;  //@ @guide 排序完成 @tts [continue] 結束程式 @layout sidebar:40 open:container close:locals
    return 0;  //@ @guide 程式結束 @tts [continue] 回傳 0，程式結束 @layout sidebar:40 open:container close:locals
}