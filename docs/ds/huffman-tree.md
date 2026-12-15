author: Alex-McAvoy, lingkerio, LvCGame

## Độ dài đường đi có trọng số của cây

Giả sử một cây nhị phân có $n$ nút lá có trọng số, tổng các tích giữa độ dài đường đi từ nút gốc đến từng nút lá và trọng số của nút lá tương ứng được gọi là **Độ dài đường đi có trọng số của cây (Weighted Path Length of Tree, WPL)**.

Đặt $w_i$ là trọng số của nút lá thứ $i$ trong cây nhị phân, $l_i$ là độ dài đường đi từ nút gốc đến nút lá thứ $i$, khi đó công thức tính WPL như sau:

$$
WPL=\sum_{i=1}^nw_il_i
$$

![](./images/huffman-tree-1.svg)

Như hình trên, quá trình tính toán và kết quả WPL như sau:

$$
WPL=2*2+3*2+4*2+7*2=4+6+8+14=32
$$

## Cấu trúc

Với một tập các nút lá có trọng số xác định cho trước, có thể dựng được nhiều cây nhị phân khác nhau, trong đó **cây nhị phân có WPL nhỏ nhất** được gọi là **Cây Huffman (Huffman Tree)**.

Trong cây Huffman, nút lá có trọng số càng nhỏ thì càng xa gốc, nút lá có trọng số càng lớn thì càng gần gốc; ngoài ra, chỉ có các nút lá có bậc là $0$, các nút còn lại đều có bậc là $2$.

## Thuật toán Huffman

Thuật toán Huffman được dùng để dựng một cây Huffman, các bước thực hiện như sau:

1.  **Khởi tạo**: Từ $n$ trọng số cho trước, dựng $n$ cây nhị phân chỉ có một nút gốc, thu được tập hợp các cây nhị phân $F$.
2.  **Chọn và gộp**: Từ tập cây nhị phân $F$, chọn **hai cây** có trọng số nút gốc **nhỏ nhất** làm cây con trái và cây con phải để tạo thành một cây nhị phân mới; trọng số của nút gốc cây nhị phân mới này bằng tổng trọng số nút gốc của cây con trái và cây con phải.
3.  **Xóa và thêm**: Xóa hai cây nhị phân đã chọn làm cây con trái và cây con phải khỏi $F$, đồng thời thêm cây nhị phân mới tạo vào $F$.
4.  Lặp lại bước 2 và bước 3, cho đến khi trong tập hợp chỉ còn lại một cây nhị phân duy nhất, cây nhị phân đó chính là cây Huffman.

![](./images/huffman-tree-2.svg)

### Chứng minh tính đúng đắn

???+ note "Bổ đề"
    Trong cây mã tiền tố tối ưu (cây Huffman), hai nút lá có trọng số nhỏ nhất luôn là các nút lá sâu nhất, và việc điều chỉnh hai nút này thành hai nút anh em ít nhất sẽ không làm mất tính tối ưu của cây mã hóa.

??? note "Chứng minh"
    Dùng phương pháp phản chứng để chứng minh mệnh đề này. Giả sử trong một cây mã tiền tố tối ưu, tồn tại hai nút lá có trọng số nhỏ nhất nhưng chúng không phải là các nút lá sâu nhất. Đặt hai nút này là $a$ và $b$, và độ sâu của chúng nhỏ hơn một nút lá sâu nhất nào đó. Với nút lá sâu nhất $c$ này, ta có thể hoán đổi vị trí của $a$ và $c$, hoặc hoán đổi vị trí của $b$ và $c$. Do thuật toán Huffman đảm bảo mỗi tầng của cây gộp theo các nút lá có trọng số nhỏ nhất, nên sau khi hoán đổi, độ dài đường đi có trọng số của cây (WPL) sẽ giảm đi. Từ mâu thuẫn này suy ra giả thiết không đúng, do đó hai nút lá có trọng số nhỏ nhất bắt buộc phải là các nút lá sâu nhất.
    
    Tiếp theo, giả sử hai nút lá có trọng số nhỏ nhất này lần lượt là $a$ và $b$, chúng có cùng độ sâu. Nếu trong một cây mã tiền tố tối ưu hai nút này không phải là hai nút anh em, giả sử tồn tại các nút khác $c$ và $d$ lần lượt là nút anh em với $a$ và $b$ (giả sử $a$ và $c$ là anh em, $b$ và $d$ là anh em). Ta có thể gộp $a$ và $b$ thành một cây con.
    
    -   Nếu tổng trọng số sau khi gộp $a$ và $b$ nhỏ hơn trọng số của $c$ hoặc $d$, thì ta có thể gộp cây con vừa tạo với nút có trọng số lớn hơn (như $c$ hoặc $d$) để tạo thành cây con mới, khi đó WPL sẽ giảm.
    -   Nếu tổng trọng số của $a$ và $b$ không nhỏ hơn trọng số của $c$ và $d$, ta có thể trực tiếp điều chỉnh $a$ và $b$ thành hai nút anh em, còn $c$ và $d$ làm một cặp nút anh em khác, khi đó WPL sẽ không tăng.
    
    Do đó, sau khi điều chỉnh như vậy, tính tối ưu không bị phá vỡ, điều phải chứng minh.

???+ note "Định lý"
    Cây mã tiền tố thu được từ thuật toán Huffman là cây mã tiền tố tối ưu.

??? note "Chứng minh"
    Ta sử dụng phương pháp quy nạp toán học để chứng minh định lý này.
    
    -   **Trường hợp cơ sở**: Khi số ký tự $n = 2$, hiển nhiên việc gộp trực tiếp hai ký tự thành một cây chính là cây mã hóa tối ưu.
    -   **Giả thiết quy nạp**: Giả sử với số ký tự $n = k$ ($k \geq 2$), thuật toán Huffman luôn cho ra cây mã tiền tố tối ưu.
    -   **Bước quy nạp**: Với số ký tự $n = k + 1$, ta chọn ra hai ký tự có trọng số nhỏ nhất trong $k+1$ ký tự, gộp chúng thành một cây con, lấy gốc của cây con làm một ký tự ảo (nút ảo). Theo bổ đề, thao tác này không làm mất tính tối ưu của cây mã tiền tố. Lúc này, ký tự ảo cùng với $k-1$ ký tự còn lại tạo thành $k$ ký tự; theo giả thiết quy nạp, khi số ký tự là $k$, thuật toán Huffman cho ra cây mã tiền tố tối ưu.
    
    Do đó, bằng quy nạp toán học, thuật toán Huffman luôn cho ra cây mã tiền tố tối ưu với mọi số lượng ký tự $n$, điều phải chứng minh.

## Mã hóa Huffman

Trong lập trình, người ta thường gán cho mỗi ký tự một mã riêng biệt để biểu diễn một tập các ký tự, gọi là **mã hóa**.

Khi mã hóa nhị phân, giả sử mọi mã đều có độ dài bằng nhau, thì để biểu diễn $n$ ký tự khác nhau cần $\left \lceil \log_2 n \right \rceil$ bit, gọi là **mã độ dài cố định**.

Nếu mọi ký tự có **tần suất sử dụng bằng nhau**, thì mã độ dài cố định chắc chắn là phương pháp mã hóa hiệu quả nhất về mặt không gian; còn nếu tần suất xuất hiện của các ký tự khác nhau, ta có thể cho ký tự có tần suất cao dùng mã ngắn nhất có thể, và ký tự có tần suất thấp dùng mã dài nhất có thể, để tạo ra một loại **mã độ dài thay đổi**, từ đó đạt được hiệu quả không gian tốt hơn.

Khi thiết kế mã độ dài thay đổi, cần xét đến tính duy nhất khi giải mã: nếu trong một bộ mã không có mã nào là tiền tố của bất kỳ mã nào khác, thì bộ mã này được gọi là **mã tiền tố**, giúp đảm bảo tính duy nhất của việc giải mã.

Cây Huffman có thể dùng để dựng **mã tiền tố ngắn nhất**, tức là **Mã hóa Huffman (Huffman Code)**, với các bước dựng như sau:

1.  Đặt tập ký tự cần mã hóa là: $d_1,d_2,\dots,d_n$, tần suất xuất hiện của chúng trong string là: $w_1,w_2,\dots,w_n$.
2.  Lấy $d_1,d_2,\dots,d_n$ làm các nút lá, và $w_1,w_2,\dots,w_n$ làm trọng số của các nút lá để dựng một cây Huffman.
3.  Quy ước nhánh trái của cây mã hóa Huffman đại diện cho $0$, nhánh phải đại diện cho $1$, khi đó string các số $0$, $1$ tạo thành từ đường đi từ nút gốc đến mỗi nút lá chính là mã của ký tự tương ứng với nút lá đó.

![](./images/huffman-tree-3.svg)

## Mã nguồn minh họa

??? note "Xây dựng cây Huffman"
    ```cpp
    struct HNode {
      int weight;
      HNode *lchild, *rchild;
    };
    
    using Htree = HNode *;
    
    Htree createHuffmanTree(int arr[], int n) {
      Htree forest[N];
      Htree root = NULL;
      for (int i = 0; i < n; i++) {  // Lưu tất cả các nút vào rừng
        Htree temp;
        temp = (Htree)malloc(sizeof(HNode));
        temp->weight = arr[i];
        temp->lchild = temp->rchild = NULL;
        forest[i] = temp;
      }
    
      for (int i = 1; i < n; i++) {  // Lặp n-1 lần để dựng cây Huffman
        int minn = -1, minnSub;  // minn là chỉ số gốc cây có giá trị nhỏ nhất,
                                 // minnSub là chỉ số gốc cây có giá trị nhỏ thứ hai
        for (int j = 0; j < n; j++) {
          if (forest[j] != NULL && minn == -1) {
            minn = j;
            continue;
          }
          if (forest[j] != NULL) {
            minnSub = j;
            break;
          }
        }
    
        for (int j = minnSub; j < n; j++) {  // Gán giá trị theo minn và minnSub
          if (forest[j] != NULL) {
            if (forest[j]->weight < forest[minn]->weight) {
              minnSub = minn;
              minn = j;
            } else if (forest[j]->weight < forest[minnSub]->weight) {
              minnSub = j;
            }
          }
        }
    
        // Dựng cây mới
        root = (Htree)malloc(sizeof(HNode));
        root->weight = forest[minn]->weight + forest[minnSub]->weight;
        root->lchild = forest[minn];
        root->rchild = forest[minnSub];
    
        forest[minn] = root;  // Gán con trỏ trỏ tới cây mới vào vị trí minn
        forest[minnSub] = NULL;  // Vị trí minnSub để trống
      }
      return root;
    }
    ```

??? note "Tính WPL của cây Huffman đã dựng"
    ```cpp
    struct HNode {
      int weight;
      HNode *lchild, *rchild;
    };
    
    using Htree = HNode *;
    
    int getWPL(
        Htree root,
        int len) {  // Cài đặt đệ quy, tính WPL cho cây Huffman đã được dựng sẵn
      if (root == NULL)
        return 0;
      else {
        if (root->lchild == NULL && root->rchild == NULL)  // Nút lá
          return root->weight * len;
        else {
          int left = getWPL(root->lchild, len + 1);
          int right = getWPL(root->rchild, len + 1);
          return left + right;
        }
      }
    }
    ```

??? note "Tính trực tiếp WPL khi chưa dựng cây Huffman"
    ```cpp
    int getWPL(int arr[], int n) {  // Tính trực tiếp WPL khi chưa dựng cây Huffman
      priority_queue<int, vector<int>, greater<int>> huffman;  // Min-heap
      for (int i = 0; i < n; i++) huffman.push(arr[i]);
    
      int res = 0;
      for (int i = 0; i < n - 1; i++) {
        int x = huffman.top();
        huffman.pop();
        int y = huffman.top();
        huffman.pop();
        int temp = x + y;
        res += temp;
        huffman.push(temp);
      }
      return res;
    }
    ```

??? note "Tính mã hóa Huffman cho dãy cho trước"
    ```cpp
    struct HNode {
      int weight;
      HNode *lchild, *rchild;
    };
    
    using Htree = HNode *;
    
    void huffmanCoding(Htree root, int len, int arr[]) {  // Tính mã hóa Huffman
      if (root != NULL) {
        if (root->lchild == NULL && root->rchild == NULL) {
          printf("结点为 %d 的字符的编码为: ", root->weight);
          for (int i = 0; i < len; i++) printf("%d", arr[i]);
          printf("\n");
        } else {
          arr[len] = 0;
          huffmanCoding(root->lchild, len + 1, arr);
          arr[len] = 1;
          huffmanCoding(root->rchild, len + 1, arr);
        }
      }
    }
    ```
