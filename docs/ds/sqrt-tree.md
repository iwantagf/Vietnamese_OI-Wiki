## Giới thiệu

Cho một dãy độ dài n là ${\left\langle a_i\right\rangle}_{i=1}^n$ và một phép toán có tính kết hợp $\circ$ (ví dụ $\gcd,\min,\max,+,\operatorname{and},\operatorname{or},\operatorname{xor}$ đều thỏa mãn tính kết hợp). Với mỗi truy vấn đoạn $[l,r]$, ta cần tính $a_l\circ a_{l+1}\circ\dotsb\circ a_{r}$.

Sqrt Tree có thể tiền xử lý trong thời gian $O(n\log\log n)$ và trả lời truy vấn trong thời gian $O(1)$.

## Giải thích

### Chia khối dãy

Trước hết, ta chia toàn bộ dãy thành $O(\sqrt{n})$ khối, mỗi khối có kích thước $O(\sqrt{n})$. Với mỗi khối, ta tính:

1.  $P_i$: truy vấn đoạn tiền tố trong khối
2.  $S_i$: truy vấn đoạn hậu tố trong khối
3.  Duy trì một mảng phụ $\left\langle B_{i,j}\right\rangle$ biểu thị kết quả của đoạn từ khối thứ $i$ đến khối thứ $j$.

Ví dụ, giả sử $\circ$ là phép cộng $+$ và dãy là $\{1,2,3,4,5,6,7,8,9\}$.

Đầu tiên, ta chia dãy thành ba khối: $\{1,2,3\},\{4,5,6\},\{7,8,9\}$.

Khi đó, kết quả đoạn tiền tố và đoạn hậu tố của mỗi khối lần lượt là:

$$
\begin{aligned}
&P_1=\{1,3,6\},S_1=\{6,5,3\}\\
&P_2=\{4,9,15\},S_2=\{15,11,6\}\\
&P_3=\{7,15,24\},S_3=\{24,17,9\}\\
\end{aligned}
$$

Mảng $B$ là:

$$
B=\begin{bmatrix}
6 & 21 & 45\\
0 & 15 & 39\\
0 & 0 & 24\\
\end{bmatrix}
$$

(Với trường hợp không hợp lệ $i>j$, ta giả sử đáp án là 0.)

Rõ ràng ta có thể tiền xử lý các giá trị này trong thời gian $O(n)$, và độ phức tạp không gian cũng là $O(n)$. Sau khi xử lý xong, ta có thể dùng chúng để trả lời các truy vấn bắc qua nhiều khối trong thời gian $O(1)$. Tuy nhiên, khi toàn bộ đoạn truy vấn nằm gọn trong một khối, ta vẫn cần xử lý thêm.

### Xây dựng một cây

Ta có thể xây dựng đệ quy cấu trúc trên bên trong mỗi khối để hỗ trợ truy vấn nội bộ khối. Khối có kích thước $1$ có thể trả lời truy vấn trong thời gian $O(1)$. Bằng cách này, ta xây dựng được một cây mà mỗi nút đại diện cho một đoạn của dãy. Các nút lá có độ dài đoạn là $1$ hoặc $2$. Một nút có kích thước $k$ sẽ có $O(\sqrt{k})$ nút con, do đó chiều cao của toàn bộ cây là $O(\log\log n)$. Tổng độ dài các đoạn ở mỗi tầng là $O(n)$, vì vậy độ phức tạp để xây dựng cây này là $O(n\log\log n)$.

??? note "Chứng minh chiều cao cây"
    Theo định nghĩa, gọi chiều cao cây con của nút «quản lý» $n$ phần tử là $T(n)$, ta có thể viết công thức truy hồi:
    
    $$
    T(n)=T(\sqrt n)+1
    $$
    
    Đặt biến phụ $n=2^m$, ta được:
    
    $$
    T(2^m)=T(2^{\frac m2})+1
    $$
    
    Tiếp tục đặt $S(m)=T(2^m)$ và thay vào, ta có:
    
    $$
    S(m)=S(\dfrac m2)+1
    $$
    
    Theo Định lý thợ (Master Theorem), ta suy ra $S(m)=O(\log m)$, do đó $T(n)=S(\log n)=O(\log\log n)$.

Bây giờ ta đã có thể trả lời truy vấn trong thời gian $O(\log\log n)$. Với truy vấn $[l,r]$, ta chỉ cần tìm nhanh nút $u$ có độ dài đoạn nhỏ nhất sao cho $u$ chứa $[l,r]$; khi đó $[l,r]$ chắc chắn nằm vắt qua các khối trong phân hoạch của $u$, nên có thể tính đáp án trong $O(1)$. Độ phức tạp tổng thể của một lần truy vấn là $O(\log\log n)$ vì chiều cao cây là $O(\log\log n)$. Tuy nhiên, ta vẫn có thể tối ưu quá trình này.

### Tối ưu hóa độ phức tạp truy vấn

Dễ dàng nghĩ đến việc tìm kiếm nhị phân theo chiều cao, sau đó kiểm tra tính hợp lệ trong $O(1)$. Như vậy độ phức tạp trở thành $O(\log\log\log n)$. Nhưng ta vẫn có thể tăng tốc quá trình này hơn nữa.

Ta giả sử:

1.  Kích thước mỗi khối đều là lũy thừa nguyên của $2$;
2.  Kích thước các khối trên cùng một tầng là giống nhau.

Để làm được điều này, ta cần thêm một số phần tử $0$ vào cuối dãy sao cho độ dài của nó trở thành một lũy thừa của $2$. Dù một số khối có thể tăng kích thước lên gấp đôi, kích thước vẫn là $O(\sqrt{k})$, nên độ phức tạp tiền xử lý chia khối vẫn là $O(n)$.

Bây giờ ta có thể dễ dàng kiểm tra xem đoạn truy vấn có nằm hoàn toàn trong một khối hay không. Với đoạn $[l,r]$ (đánh chỉ số từ 0), ta viết hai đầu mút dưới dạng nhị phân. Lấy ví dụ với $k=4, l=39, r=46$, biểu diễn nhị phân là:

$$
l = 39_{10} = 100111_2,
r = 46_{10} = 101110_2
$$

Ta biết độ dài đoạn ở mỗi tầng là như nhau, và kích thước các khối cũng như nhau (trong ví dụ trên là $2^k=2^4=16$). Các khối này phủ kín toàn bộ dãy, do đó khối đầu tiên đại diện cho các phần tử $[0,15]$ (biểu diễn nhị phân là $[000000_2,001111_2]$), khối thứ hai đại diện cho đoạn phần tử $[16,31]$ (biểu diễn nhị phân là $[010000_2,011111_2]$), và cứ tiếp tục như vậy. Ta nhận thấy vị trí của các phần tử nằm trong cùng một khối chỉ khác nhau ở $k$ bit cuối trong biểu diễn nhị phân (với $k=4$ ở ví dụ trên). Và $l,r$ trong ví dụ cũng chỉ khác nhau ở $k$ bit cuối, do đó chúng nằm trong cùng một khối.

Vì vậy, ta chỉ cần kiểm tra xem hai đầu mút của đoạn có chỉ khác nhau ở $k$ bit cuối hay không, tức là $l\oplus r\le 2^k-1$. Nhờ đó ta có thể tìm nhanh tầng chứa đoạn đáp án:

1.  Với mỗi $i\in [1,n]$, ta tìm vị trí bit $1$ cao nhất của $i$;
2.  Khi có một truy vấn $[l,r]$, ta tính bit cao nhất của $l\oplus r$, từ đó có thể xác định nhanh tầng chứa đoạn đáp án.

Như vậy ta có thể trả lời truy vấn trong thời gian $O(1)$.

## Quá trình cập nhật phần tử

Ta có thể cập nhật phần tử trên Sqrt Tree, cả cập nhật điểm và cập nhật đoạn đều được hỗ trợ.

### Cập nhật điểm

Xét một thao tác gán tại một điểm $a_x=val$, ta muốn cập nhật thông tin cho thao tác này một cách hiệu quả.

#### Cài đặt ngây thơ

Trước tiên hãy xem Sqrt Tree sẽ thay đổi như thế nào sau một lần cập nhật điểm.

Xét một nút có độ dài $l$ cùng các dãy tương ứng: $\left\langle P_i\right\rangle,\left\langle S_i\right\rangle,\left\langle B_{i,j}\right\rangle$. Dễ thấy trong $\left\langle P_i\right\rangle$ và $\left\langle S_i \right\rangle$ đều chỉ có $O(\sqrt{l})$ phần tử thay đổi. Còn trong $\left\langle B_{i,j}\right\rangle$ thì có $O(l)$ phần tử thay đổi. Do đó cần cập nhật $O(l)$ phần tử trên cây. Vì vậy độ phức tạp cập nhật điểm trên Sqrt Tree là $O(n+\sqrt{n}+\sqrt{\sqrt{n}}+\dotsb)=O(n)$.

#### Dùng Sqrt Tree thay thế mảng B

Nhận thấy nút thắt cổ chai của cập nhật điểm nằm ở việc cập nhật $\left\langle B_{i,j}\right\rangle$ của nút gốc. Vì thế ta thử dùng một Sqrt Tree khác để thay thế $\left\langle B_{i,j}\right\rangle$ của nút gốc, gọi nó là $index$. Vai trò của nó giống như mảng hai chiều ban đầu, duy trì đáp án cho truy vấn trên các khối nguyên vẹn. Các nút không phải nút gốc vẫn dùng $\left\langle B_{i,j}\right\rangle$ để duy trì. Lưu ý, nếu nút gốc của một Sqrt Tree có cấu trúc $index$, ta gọi Sqrt Tree đó là **có chỉ mục** (indexed); nếu nút gốc của một Sqrt Tree có cấu trúc $\left\langle B_{i,j}\right\rangle$, ta gọi nó là **không có chỉ mục** (unindexed). Bản thân cây $index$ là cây không có chỉ mục.

Do đó, ta có thể cập nhật cây có $index$ như sau:

1.  Cập nhật $\left\langle P_i\right\rangle$ và $\left\langle S_i\right\rangle$ trong thời gian $O(\sqrt{n})$.
2.  Cập nhật $index$: độ dài của nó là $O(n)$, nhưng ta chỉ cần cập nhật một phần tử trong đó (phần tử đại diện cho khối bị thay đổi). Độ phức tạp thời gian của bước này là $O(\sqrt{n})$ (sử dụng thuật toán cài đặt ngây thơ).
3.  Đi vào nút con có sự thay đổi và sử dụng thuật toán cài đặt ngây thơ để cập nhật thông tin trong thời gian $O(\sqrt{n})$.

Lưu ý rằng độ phức tạp truy vấn vẫn là $O(1)$, vì ta dùng cây $index$ tối đa một lần. Như vậy độ phức tạp của cập nhật điểm là $O(\sqrt{n})$.

### Cập nhật một đoạn

Sqrt Tree cũng hỗ trợ thao tác gán đoạn $\operatorname{Update}(l,r,x)$, tức là biến toàn bộ các số trong đoạn $[l,r]$ thành $x$. Đối với thao tác này ta có hai cách cài đặt: một cách tốn $O(\sqrt{n}\log\log n)$ để cập nhật thông tin và $O(1)$ để truy vấn; cách còn lại cập nhật thông tin trong $O(\sqrt{n})$, nhưng thời gian truy vấn sẽ tăng lên $O(\log\log n)$.

Ta có thể gắn nhãn lười (lazy tag) trên Sqrt Tree giống như trên Cây phân đoạn (Segment Tree). Tuy nhiên trên Sqrt Tree có một điểm khác biệt: vì việc đẩy nhãn lười của một nút xuống dưới có thể đạt độ phức tạp $O(\sqrt{n})$, nên ta không đẩy nhãn xuống trong lúc truy vấn, mà kiểm tra xem nút cha có nhãn hay không, nếu có nhãn thì mới đẩy nó xuống.

#### Cách cài đặt thứ nhất

Ở cách cài đặt thứ nhất, ta chỉ gắn nhãn lười cho các nút ở tầng $1$ (các nút có độ dài đoạn là $O(\sqrt{n})$), và khi đẩy nhãn xuống sẽ cập nhật trực tiếp toàn bộ cây con với độ phức tạp $O(\sqrt{n}\log\log n)$. Quá trình thực hiện như sau:

1.  Xét các nút ở tầng $1$, với những nút bị đoạn cập nhật chứa hoàn toàn, gắn một nhãn lười cho chúng;

2.  Có hai khối chỉ bị phủ một phần đoạn, ta trực tiếp **xây dựng lại** hai khối này trong thời gian $O(\sqrt{n}\log\log n)$. Nếu bản thân khối đó đang mang nhãn lười từ lần cập nhật trước, ta tiện thể đẩy nhãn xuống khi xây dựng lại;

3.  Cập nhật $\left\langle P_i\right\rangle$ và $\left\langle S_i\right\rangle$ của nút gốc với độ phức tạp thời gian $O(\sqrt{n})$;

4.  Xây dựng lại cây $index$ với độ phức tạp thời gian $O(\sqrt{n}\log\log n)$.

Giờ ta đã có thể hoàn thành việc cập nhật đoạn một cách hiệu quả. Vậy làm thế nào để trả lời truy vấn dựa vào nhãn lười? Cách làm như sau:

1.  Nếu đoạn truy vấn của ta nằm gọn trong một khối có nhãn lười, có thể dùng nhãn lười để tính đáp án;

2.  Nếu truy vấn của ta bao gồm nhiều khối, ta chỉ cần quan tâm đến đáp án của khối không nguyên vẹn ngoài cùng bên trái và ngoài cùng bên phải. Đáp án của các khối ở giữa có thể truy vấn trong cây $index$ (vì cây $index$ được xây dựng lại sau mỗi lần cập nhật), độ phức tạp là $O(1)$.

Do đó độ phức tạp truy vấn vẫn là $O(1)$.

#### Cách cài đặt thứ hai

Ở cách cài đặt này, ta có thể gắn nhãn lười lên mọi nút. Do đó, khi xử lý truy vấn cần xét đến nhãn lười của các nút tổ tiên, nên độ phức tạp truy vấn sẽ trở thành $O(\log\log n)$. Tuy nhiên, độ phức tạp cập nhật thông tin sẽ trở nên nhanh hơn. Quá trình thực hiện như sau:

1.  Với các khối bị đoạn cập nhật chứa hoàn toàn, ta gắn nhãn lười lên các khối đó, độ phức tạp $O(\sqrt{n})$;
2.  Với các khối bị đoạn cập nhật phủ một phần, cập nhật $\left\langle P_i\right\rangle$ và $\left\langle S_i\right\rangle$, độ phức tạp $O(\sqrt{n})$ (vì chỉ có hai khối bị sửa đổi);
3.  Cập nhật cây $index$, độ phức tạp $O(\sqrt{n})$ (sử dụng cùng thuật toán cập nhật);
4.  Với các cây con không có chỉ mục, cập nhật $\left\langle B_{i,j}\right\rangle$ của chúng;
5.  Cập nhật đệ quy hai đoạn không bị phủ hoàn toàn.

Độ phức tạp thời gian là $O(\sqrt{n}+\sqrt{\sqrt{n}}+\dotsb)=O(\sqrt{n})$.

## Cài đặt

Cài đặt dưới đây dựng cây trong thời gian $O(n\log\log n)$, trả lời truy vấn trong thời gian $O(1)$, và cập nhật điểm trong thời gian $O(\sqrt{n})$.

```cpp
SqrtTreeItem op(const SqrtTreeItem &a, const SqrtTreeItem &b);

int log2Up(int n) {
  int res = 0;
  while ((1 << res) < n) {
    res++;
  }
  return res;
}

class SqrtTree {
 private:
  int n, lg, indexSz;
  vector<SqrtTreeItem> v;
  vector<int> clz, layers, onLayer;
  vector<vector<SqrtTreeItem>> pref, suf, between;

  void buildBlock(int layer, int l, int r) {
    pref[layer][l] = v[l];
    for (int i = l + 1; i < r; i++) {
      pref[layer][i] = op(pref[layer][i - 1], v[i]);
    }
    suf[layer][r - 1] = v[r - 1];
    for (int i = r - 2; i >= l; i--) {
      suf[layer][i] = op(v[i], suf[layer][i + 1]);
    }
  }

  void buildBetween(int layer, int lBound, int rBound, int betweenOffs) {
    int bSzLog = (layers[layer] + 1) >> 1;
    int bCntLog = layers[layer] >> 1;
    int bSz = 1 << bSzLog;
    int bCnt = (rBound - lBound + bSz - 1) >> bSzLog;
    for (int i = 0; i < bCnt; i++) {
      SqrtTreeItem ans;
      for (int j = i; j < bCnt; j++) {
        SqrtTreeItem add = suf[layer][lBound + (j << bSzLog)];
        ans = (i == j) ? add : op(ans, add);
        between[layer - 1][betweenOffs + lBound + (i << bCntLog) + j] = ans;
      }
    }
  }

  void buildBetweenZero() {
    int bSzLog = (lg + 1) >> 1;
    for (int i = 0; i < indexSz; i++) {
      v[n + i] = suf[0][i << bSzLog];
    }
    build(1, n, n + indexSz, (1 << lg) - n);
  }

  void updateBetweenZero(int bid) {
    int bSzLog = (lg + 1) >> 1;
    v[n + bid] = suf[0][bid << bSzLog];
    update(1, n, n + indexSz, (1 << lg) - n, n + bid);
  }

  void build(int layer, int lBound, int rBound, int betweenOffs) {
    if (layer >= (int)layers.size()) {
      return;
    }
    int bSz = 1 << ((layers[layer] + 1) >> 1);
    for (int l = lBound; l < rBound; l += bSz) {
      int r = min(l + bSz, rBound);
      buildBlock(layer, l, r);
      build(layer + 1, l, r, betweenOffs);
    }
    if (layer == 0) {
      buildBetweenZero();
    } else {
      buildBetween(layer, lBound, rBound, betweenOffs);
    }
  }

  void update(int layer, int lBound, int rBound, int betweenOffs, int x) {
    if (layer >= (int)layers.size()) {
      return;
    }
    int bSzLog = (layers[layer] + 1) >> 1;
    int bSz = 1 << bSzLog;
    int blockIdx = (x - lBound) >> bSzLog;
    int l = lBound + (blockIdx << bSzLog);
    int r = min(l + bSz, rBound);
    buildBlock(layer, l, r);
    if (layer == 0) {
      updateBetweenZero(blockIdx);
    } else {
      buildBetween(layer, lBound, rBound, betweenOffs);
    }
    update(layer + 1, l, r, betweenOffs, x);
  }

  SqrtTreeItem query(int l, int r, int betweenOffs, int base) {
    if (l == r) {
      return v[l];
    }
    if (l + 1 == r) {
      return op(v[l], v[r]);
    }
    int layer = onLayer[clz[(l - base) ^ (r - base)]];
    int bSzLog = (layers[layer] + 1) >> 1;
    int bCntLog = layers[layer] >> 1;
    int lBound = (((l - base) >> layers[layer]) << layers[layer]) + base;
    int lBlock = ((l - lBound) >> bSzLog) + 1;
    int rBlock = ((r - lBound) >> bSzLog) - 1;
    SqrtTreeItem ans = suf[layer][l];
    if (lBlock <= rBlock) {
      SqrtTreeItem add =
          (layer == 0) ? (query(n + lBlock, n + rBlock, (1 << lg) - n, n))
                       : (between[layer - 1][betweenOffs + lBound +
                                             (lBlock << bCntLog) + rBlock]);
      ans = op(ans, add);
    }
    ans = op(ans, pref[layer][r]);
    return ans;
  }

 public:
  SqrtTreeItem query(int l, int r) { return query(l, r, 0, 0); }

  void update(int x, const SqrtTreeItem &item) {
    v[x] = item;
    update(0, 0, n, 0, x);
  }

  SqrtTree(const vector<SqrtTreeItem> &a)
      : n((int)a.size()), lg(log2Up(n)), v(a), clz(1 << lg), onLayer(lg + 1) {
    clz[0] = 0;
    for (int i = 1; i < (int)clz.size(); i++) {
      clz[i] = clz[i >> 1] + 1;
    }
    int tlg = lg;
    while (tlg > 1) {
      onLayer[tlg] = (int)layers.size();
      layers.push_back(tlg);
      tlg = (tlg + 1) >> 1;
    }
    for (int i = lg - 1; i >= 0; i--) {
      onLayer[i] = max(onLayer[i], onLayer[i + 1]);
    }
    int betweenLayers = max(0, (int)layers.size() - 1);
    int bSzLog = (lg + 1) >> 1;
    int bSz = 1 << bSzLog;
    indexSz = (n + bSz - 1) >> bSzLog;
    v.resize(n + indexSz);
    pref.assign(layers.size(), vector<SqrtTreeItem>(n + indexSz));
    suf.assign(layers.size(), vector<SqrtTreeItem>(n + indexSz));
    between.assign(betweenLayers, vector<SqrtTreeItem>((1 << lg) + bSz));
    build(0, 0, n, 0);
  }
};
```

## Bài tập

[CodeChef - SEGPROD](https://www.codechef.com/NOV17/problems/SEGPROD)

**Trang này chủ yếu được dịch từ [Sqrt Tree - Algorithms for Competitive Programming](https://cp-algorithms.com/data_structures/sqrt-tree.html), theo giấy phép CC-BY-SA 4.0.**