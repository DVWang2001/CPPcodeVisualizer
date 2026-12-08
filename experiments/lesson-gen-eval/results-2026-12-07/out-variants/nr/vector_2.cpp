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
    int n = arr.size();         //@ @guide [泡沫排序#blue] n={n} @tts [next] 先把陣列長度記下來，n 等於 {n} @layout sidebar:55 open:container close:locals
    for (int i = 0; i < n; i++) {   //@ @guide 外層迴圈：第 {i} 輪 @tts [next] 開始第 {i} 輪 | @2 [next] 這一輪結束了，看還有沒有下一輪 @layout sidebar:55 open:container
        for (int j = 0; j < n - i - 1; j++) {   //@ @guide 內層迴圈：比較第 {j} 個與第 {j+1} 個 @tts [next] 開始比較，目前 j 等於 {j} | @2 [next] 這一輪比完了，看還有沒有下一個 j @layout sidebar:55 open:container
            if (arr[j] > arr[j + 1]) {  //@ @guide {arr[j]:orange} 與 {arr[j+1]:lime} 比大小 @tts [next] 第 {j} 個數字 {arr[j]} 跟第 {j+1} 個數字 {arr[j+1]} 比大小 | @2 [next] 再比一次 @layout pop:arr:orange pop:arr:lime
                swap(arr[j], arr[j + 1]);   //@ @guide {arr[j]:lightblue} 與 {arr[j+1]:lightblue} 交換 @tts [next] {arr[j]} 比 {arr[j+1]} 大，順序不對，交換它們 @layout pull:arr:orange,lime->lightblue
            }
        }
    }
}

int main() {
    vector<int> arr = {3, 1, 2};  //@ @guide {arr} @tts [next] 準備要排序的陣列，目前是 {arr} @layout sidebar:55 open:container close:locals
    bubbleSort(arr);  //@ @guide [呼叫 bubbleSort#red] @tts [step-in] 現在呼叫泡沫排序，進去看看裡面怎麼排 @layout sidebar:50 open:callgraph,container
    cout << "排序後：";  //@ @guide {arr} @tts [next] 排序結束，回到 main，陣列變成 {arr} @layout sidebar:55 open:container close:callgraph
    for (int x : arr) cout << x << " ";  //@ @guide {arr} @tts [next] 印出排序後的結果 @layout sidebar:55 open:container
    cout << endl;  //@ @guide {arr} @tts [next] 換行，結束 @layout sidebar:55 open:container
    return 0;  //@ @guide @tts [continue] 程式結束 @layout sidebar:55 open:container
}