author: ChungZH, billchenchina, Chrogeek, Early0v0, ethan-enhe, HeRaNO, hsfzLZH1, iamtwz, Ir1d, konnyakuxzy, luoguojie, Marcythm, orzAtalod, StudyingFather, wy-luke, Xeonacid, CCXXXI, chenryang, chenzheAya, CJSoft, cjsoft, countercurrent-time, DawnMagnet, Enter-tainer, GavinZhengOI, Haohu Shen, Henry-ZHR, hjsjhn, hly1204, jaxvanyang, Jebearssica, kenlig, ksyx, megakite, Menci, moon-dim, NachtgeistW, onelittlechildawa, ouuan, shadowice1984, shawlleyw, shuzhouliu, SukkaW, Tiphereth-A, x2e6, Ycrpro, yifan0305, zeningc

Hợp nhất và tách cây phân đoạn là các kỹ thuật thường dùng của cây phân đoạn (Segment Tree), phổ biến trong các bài toán dùng cây phân đoạn trọng số để duy trì đa tập hợp (multiset).

Ví dụ, tại một số nút trên cây có nhiều thao tác, nếu cần truyền thông tin từ nút con lên nút cha theo hướng từ dưới lên, mà thông tin tại mỗi nút đơn lẻ lại thuận tiện để duy trì bằng cây phân đoạn, thì có thể áp dụng kỹ thuật hợp nhất cây phân đoạn để kiểm soát độ phức tạp tổng thể.

## Hợp nhất cây phân đoạn

### Quy trình

Đúng như tên gọi, hợp nhất cây phân đoạn là việc xây dựng một cây phân đoạn mới mà mỗi nút của cây này là kết quả hợp nhất từ hai nút tương ứng của hai cây phân đoạn ban đầu. Kỹ thuật này thường được dùng để duy trì thông tin trên cây hoặc trên đồ thị.

Việc mỗi lần đều dựng đầy đủ một cây phân đoạn mới là bất khả thi, do đó cần sử dụng cây phân đoạn cấp phát động.

Về bản chất, hợp nhất cây phân đoạn khá vét cạn:

Giả sử hai cây phân đoạn là A và B, ta bắt đầu đệ quy hợp nhất từ nút số 1.

Khi đệ quy đến một nút nào đó, nếu nút tương ứng trên cây A hoặc cây B rỗng, ta trả về trực tiếp nút tương ứng trên cây còn lại; ở đây đã tận dụng đặc tính của cây phân đoạn cấp phát động.

Nếu đệ quy đến nút lá, ta hợp nhất hai nút tương ứng trên hai cây.

Cuối cùng, cập nhật nút hiện tại dựa theo các nút con rồi trả về.

???+ note "Độ phức tạp của hợp nhất cây phân đoạn"
    Hiển nhiên, đối với hai cây phân đoạn đầy đủ, độ phức tạp của một lần hợp nhất là $O(n)$. Tuy nhiên trên thực tế, loại thường được sử dụng là cây phân đoạn trọng số, tổng số nút của tất cả các cây phân đoạn cần hợp nhất không chênh lệch nhiều so với quy mô của $n$. Hơn nữa khi hợp nhất thường không hợp nhất lặp lại cùng một cây phân đoạn, nên số nút tăng thêm cuối cùng vào khoảng bậc $n\log n$. Như vậy, tổng độ phức tạp để hợp nhất tất cả các cây phân đoạn là bậc $O(n\log n)$. Tất nhiên, trong một số trường hợp, heap có thể hợp nhất (mergeable heap) có thể là lựa chọn tốt hơn.

### Cài đặt

```cpp
int merge(int a, int b, int l, int r) {
  if (!a) return b;
  if (!b) return a;
  if (l == r) {
    // do something...
    return a;
  }
  int mid = (l + r) >> 1;
  tr[a].l = merge(tr[a].l, tr[b].l, l, mid);
  tr[a].r = merge(tr[a].r, tr[b].r, mid + 1, r);
  pushup(a);
  return a;
}
```

### Bài tập ví dụ

???+ note "[luogu P4556 \[Vani có hẹn\] Đuôi ngày mưa / 【Mẫu】Hợp nhất cây phân đoạn](https://www.luogu.com.cn/problem/P4556)"
    ??? note "Ý tưởng giải"
        Bài mẫu về hợp nhất cây phân đoạn, dùng mảng hiệu (Difference Array) để chuyển các thao tác cập nhật trên cây thành cập nhật điểm, sau đó DFS từ dưới lên kết hợp hợp nhất cây phân đoạn để thống kê đáp án.
    
    ??? note "Mã nguồn tham khảo"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-merge.cpp"
        ```

## Tách cây phân đoạn

### Quy trình

Tách cây phân đoạn thực chất là quá trình ngược lại của hợp nhất cây phân đoạn. Tách cây phân đoạn chỉ áp dụng cho dãy có thứ tự, với dãy không có thứ tự thì không có ý nghĩa, và thường được dùng trong cây phân đoạn trọng số cấp phát động.

Lưu ý, khi đồng thời tồn tại cả tách và hợp nhất, lúc hợp nhất bắt buộc phải thu hồi nút để tránh việc chiếm dụng trùng lặp nút khi tách.

Tách đoạn $[l,r]$ ra khỏi một cây phân đoạn có khoảng $[1,N]$ để dựng một cây mới:

Bắt đầu đệ quy tách từ nút số 1, khi nút không tồn tại hoặc khoảng $[s,t]$ mà nút đại diện không giao với $[l,r]$ thì quay lui trực tiếp.

Khi $[s,t]$ và $[l,r]$ có giao nhau thì cần cấp phát một nút mới.

Khi $[s,t]$ nằm trọn trong $[l,r]$, cần nối trực tiếp nút hiện tại xuống dưới cây mới, đồng thời ngắt cạnh cũ.

???+ note "Độ phức tạp của tách cây phân đoạn"
    Có thể thấy số cạnh bị ngắt tối đa chỉ có $\log n$ cạnh, do đó độ phức tạp thời gian cho mỗi lần tách cuối cùng là $O(\log n)$, tương đương với độ phức tạp của truy vấn đoạn.

### Cài đặt

```cpp
void split(int &p, int &q, int s, int t, int l, int r) {
  if (t < l || r < s) return;
  if (!p) return;
  if (l <= s && t <= r) {
    q = p;
    p = 0;
    return;
  }
  if (!q) q = New();
  int m = s + t >> 1;
  if (l <= m) split(ls[p], ls[q], s, m, l, r);
  if (m < r) split(rs[p], rs[q], m + 1, t, l, r);
  push_up(p);
  push_up(q);
}
```

### Bài tập ví dụ

???+ note "[P5494 【Mẫu】Tách cây phân đoạn](https://www.luogu.com.cn/problem/P5494)"
    ??? note "Ý tưởng giải"
        Bài mẫu về tách cây phân đoạn, tách đoạn $[x,y]$ ra.
        
        -   Hợp nhất cây $t$ vào cây $p$: chỉ cần một lần hợp nhất.
        
        -   Chèn $x$ số $q$ vào cây $p$: cập nhật điểm.
        
        -   Truy vấn số lượng phần tử trong $[x,y]$: tính tổng đoạn.
        
        -   Truy vấn phần tử nhỏ thứ $k$.
    
    ??? note "Mã nguồn tham khảo"
        ```cpp
        --8<-- "docs/ds/code/seg/seg-split.cpp"
        ```

## Bài tập

-   [Luogu P4556 \[Vani có hẹn\] Đuôi ngày mưa / 【Mẫu】Hợp nhất cây phân đoạn](https://www.luogu.com.cn/problem/P4556)
-   [Luogu P5494 【Mẫu】Tách cây phân đoạn](https://www.luogu.com.cn/problem/P5494)
-   [Luogu P1600 Ngày nào cũng thích chạy bộ](https://www.luogu.com.cn/problem/P1600)
-   [Luogu P4577 \[FJOI2018\] Bài toán tập đoàn lãnh đạo](https://www.luogu.com.cn/problem/P4577)
-   [Luogu P2824 \[HEOI2016/TJOI2016\] Sắp xếp](https://www.luogu.com.cn/problem/P2824)
