## Persistent Treap không xoay { #treap-không-xoay-bền-bỉ }

### Kiến thức tiên quyết

**Persistent Balanced Tree thường dùng trong OI** nói chung là **Persistent Treap không xoay**, vì vậy khuyến nghị nên học [**Treap không xoay**](./treap.md) trước.

### Ý tưởng / Cách làm

Đối với Treap không xoay, bằng cách sao chép các nút đi qua trên đường đi trong quá trình thực hiện thao tác **Merge** và **Split** (thường sao chép trong thao tác **Split**, đảm bảo không ảnh hưởng đến các phiên bản trước đó), ta có thể hoàn thành việc làm lưu phiên bản.

Đối với Treap có xoay, cùng với việc sao chép các nút đi qua trên đường đi, còn cần sao chép các nút bị ảnh hưởng bởi phép xoay (nếu nút đó đã là nút được sao chép trong thao tác này rồi thì không cần sao chép lại). Một phép xoay thông thường chỉ ảnh hưởng đến hai nút, do đó không làm tăng độ phức tạp thời gian.

Phương pháp trên thường được gọi là path copying (sao chép đường đi).

"Mọi thao tác được hỗ trợ đều có thể hoàn thành thông qua **Merge Split Newnode Build**", trong đó thao tác **Build** chỉ dùng để dựng cây nên không cần bận tâm, **Newnode** (tạo nút mới) chính là công cụ dùng để làm lưu phiên bản.

Hãy quan sát **Merge** và **Split**, ta sẽ phát hiện cả hai đều là thao tác từ trên xuống dưới!

Vì vậy ta hoàn toàn có thể **tham khảo thao tác lưu phiên bản của Segment Tree** để lưu phiên bản cho nó.

### Thao tác lưu phiên bản { #thao-tác-bền-bỉ-hóa }

**Persistent** là một loại thao tác đối với **cấu trúc dữ liệu**, tức là lưu giữ thông tin lịch sử, giúp về sau có thể truy xuất lại các phiên bản lịch sử trước đó.

Đối với **Persistent Segment Tree**, mỗi lần tạo một phiên bản lịch sử mới chính là sao chép lại **đường đi sửa đổi dọc theo cây**.

Vậy đối với Persistent Treap (phiên bản thường dùng hiện nay trong OI):

Sau khi sao chép một nút $X_{a}$ (phiên bản thứ $a$ của nút $X$) thành phiên bản mới $X_{a+1}$ (phiên bản thứ $a+1$ của nút $X$):

-   Nếu một nút con $Y$ nào đó không cần sửa đổi thông tin, thì chỉ cần cho con trỏ của $X_{a+1}$ trỏ trực tiếp đến $Y_{a}$ (phiên bản thứ $a$ của nút $Y$) là được.
-   Ngược lại, nếu cần sửa đổi $Y$, thì khi **đệ quy xuống tầng dưới**, ta **tạo mới** nút $Y_{a+1}$ (phiên bản thứ $a+1$ của nút $Y$) để **lưu trữ thông tin mới**, đồng thời cho con trỏ của $X_{a+1}$ trỏ đến $Y_{a+1}$ (phiên bản thứ $a+1$ của nút $Y$).

### Lưu phiên bản { #bền-bỉ-hóa }

Những thứ cần thiết:

-   Một mảng `struct` để lưu thông tin của **mỗi nút** (thường gọi là mảng `tree`); (tất nhiên nếu bạn viết cây cân bằng **phiên bản con trỏ** thì có thể cân nhắc không dùng mảng này)

-   Một **mảng nút gốc**, lưu *gốc cây* của mỗi phiên bản; mỗi khi truy vấn thông tin phiên bản thì bắt đầu từ **nút được lưu trong mảng gốc**;

-   `split()` tách: **tách một cây thành hai cây**

-   `merge()` gộp: **gộp hai cây lại theo trọng số ngẫu nhiên**

-   `newNode()` tạo một nút mới

-   `build()` dựng cây

#### Split

Đối với **thao tác tách**, mỗi lần tách đường đi sẽ **tạo nút mới** trỏ đến đường đi được tách ra, dùng `std::pair` để lưu gốc của hai cây mới được tách ra.

`split(x,k)` trả về một `std::pair`;

Biểu thị việc đặt $k$ phần tử đầu tiên của cây có gốc là $x$ vào **một cây**, các nút còn lại tạo thành cây kia, trả về gốc của hai cây này (`first` là gốc cây thứ nhất, `second` là gốc cây thứ hai).

-   Nếu $key$ của **cây con trái** của $x$ thỏa mãn $\geq k$, thì **đệ quy trực tiếp vào cây con trái**, gộp cây thứ hai tách được từ cây con trái với **cây con phải** của $x$ hiện tại.
-   Ngược lại đệ quy vào **cây con phải**.

```cpp
static std::pair<int, int> _split(int _x, int k) {
  if (_x == 0)
    return std::make_pair(0, 0);
  else {
    int _vs = ++_cnt;  // Tạo nút mới (tinh hoa của tính bền bỉ)
    _trp[_vs] = _trp[_x];
    std::pair<int, int> _y;
    if (_trp[_vs].key <= k) {
      _y = _split(_trp[_vs].leaf[1], k);
      _trp[_vs].leaf[1] = _y.first;
      _y.first = _vs;
    } else {
      _y = _split(_trp[_vs].leaf[0], k);
      _trp[_vs].leaf[0] = _y.second;
      _y.second = _vs;
    }
    _trp[_vs]._update();
    return _y;
  }
}
```

#### Merge

`merge(x,y)` trả về gốc của cây sau khi gộp.

Tương tự cài đặt bằng đệ quy. Nếu **trọng số ngẫu nhiên của x** > **trọng số ngẫu nhiên của y**, thì `merge(x_{rc},y)`, ngược lại `merge(x,y_{lc})`.

```cpp
static int _merge(int _x, int _y) {
  if (_x == 0 || _y == 0)
    return _x ^ _y;
  else {
    if (_trp[_x].fix < _trp[_y].fix) {
      _trp[_x].leaf[1] = _merge(_trp[_x].leaf[1], _y);
      _trp[_x]._update();
      return _x;
    } else {
      _trp[_y].leaf[0] = _merge(_x, _trp[_y].leaf[0]);
      _trp[_y]._update();
      return _y;
    }
  }
}
```

## Persistent WBLT { #wblt-bền-bỉ }

### Kiến thức tiên quyết

Persistent WBLT được cải tiến từ WBLT, vì vậy trước tiên hãy học [WBLT](./wblt.md).

### Ý tưởng / Cách làm

Sử dụng phương pháp **sao chép đường đi**, sao chép các nút **đã bị sửa đổi** trong một thao tác, không làm ảnh hưởng đến các nút trước đó.

### Xử lý lazy tag { #xử-lý-nhãn-lười-lazy-tag }

Khi xử lý lazy tag, cần chú ý: trên một cây Persistent WBLT, một nút có thể có nhiều nút cha, nhưng số lượng nút con chỉ có thể là $0$ hoặc $2$. Thao tác đẩy lazy tag xuống của `pushdown` chỉ ảnh hưởng đến các con của nó; việc ta thực hiện `pushdown` trên một nút sẽ không gây ảnh hưởng xấu lên chính nút đó; nhưng nút con có thể còn có các nút cha khác, việc đẩy nhãn của nút hiện tại xuống nút con có thể dẫn đến ở phiên bản của nút cha khác xuất hiện thêm một lazy tag không thuộc về phiên bản đó, điều này là sai; trừ khi nút con của nó chỉ có duy nhất một nút cha là nó. Vì vậy khi `pushdown` cần sao chép các nút con, rồi gắn lazy tag vào các nút con mới.

### Cài đặt sao chép đường đi

Khi sao chép đường đi, có thể định nghĩa hàm `refresh`, nhận tham chiếu đến nút $p$, sao chép nút $p$, và gán lại nút mới cho $p$. Nguyên tắc sử dụng hàm `refresh` là: nếu sắp sửa đổi chính nó, hoặc các nút con mà nó sở hữu sắp có sự thay đổi (chứ không phải sắp sửa đổi thông tin của nút con của nó), thì gọi `refresh` cho nó, ngược lại không cần.

Đối với các truy vấn tĩnh, ngoại trừ `pushdown` ra thì đều không cần `refresh`. Nếu đảm bảo mọi thao tác đều thực hiện sao chép đường đi, thì thứ tự của `pushdown` và `refresh` không quan trọng.

### Tối ưu nhỏ dành cho Persistent WBLT { #tối-ưu-nhỏ-dành-cho-wblt-bền-bỉ }

Ở đây có một tối ưu. Nhận thấy khi `pushdown` phải sao chép hai nút, ta có thể viết theo kiểu giữ nhãn vĩnh viễn (không đẩy xuống), nhưng như vừa nói, nếu nút con của nó chỉ có một nút cha là nó thì có thể không cần sao chép. Lợi dụng tính chất này, có thể giảm bớt việc sao chép nút dư thừa.

Xét việc ghi lại mỗi nút có bao nhiêu nút cha (coi gốc của mỗi phiên bản đều có một nút cha), ký hiệu là $use$. Mỗi lần `refresh`, nếu $use\leq 1$ thì không cần sao chép lại nút, ngược lại tạo nút mới và giảm $use$ đi $1$, biểu thị nút cha đã mang nút con này đi, nhờ vậy nút cha có thể tùy ý sửa đổi nút mới mà không ảnh hưởng đến các phiên bản khác. Ngoài ra, mỗi lần sao chép nút, nếu nút có con thì tăng $use$ của hai nút con lên $1$; khi gộp hai cây con, nút trả về cũng đóng góp một nút cha ($use$) cho hai nút con; khi xóa nút, cả hai nút con đều mất đi một nút cha: làm như vậy có thể tối ưu một phần thời gian và bộ nhớ.

### Cài đặt mã nguồn

??? note "Mã nguồn đầy đủ (Cây cân bằng văn nghệ persistent)"
    ```cpp
    --8<-- "docs/ds/code/persistent-balanced/persistent-wblt.cpp"
    ```

## Bài tập ví dụ

???+ note "[Luogu P3835【Mẫu】Persistent Balanced Tree](https://www.luogu.com.cn/problem/P3835)"
    Bạn cần cài đặt một cấu trúc dữ liệu, yêu cầu cung cấp các thao tác sau (ban đầu cấu trúc dữ liệu không có dữ liệu):
    
    1.  Chèn số $x$;
    2.  Xóa số $x$ (nếu có nhiều số giống nhau, chỉ xóa một số; nếu không có hãy bỏ qua thao tác này);
    3.  Truy vấn thứ hạng của số $x$ (thứ hạng được định nghĩa là số lượng số nhỏ hơn số hiện tại + 1);
    4.  Truy vấn số có thứ hạng là $x$;
    5.  Tìm tiền tố (predecessor) của $x$ (tiền tố được định nghĩa là số lớn nhất nhỏ hơn $x$, nếu không tồn tại in ra $-2\,147\,483\,647$);
    6.  Tìm hậu tố (successor) của $x$ (hậu tố được định nghĩa là số nhỏ nhất lớn hơn $x$, nếu không tồn tại in ra $2\,147\,483\,647$).
    
    Các thao tác trên đều dựa trên một phiên bản lịch sử nào đó, đồng thời tạo ra một phiên bản mới (thao tác 3, 4, 5, 6 tức là giữ nguyên phiên bản gốc không đổi). Số hiệu của mỗi phiên bản chính là số thứ tự của thao tác. Đặc biệt, phiên bản ban đầu có số hiệu là 0.

Chính là phiên bản persistent của bài **Cây cân bằng thông thường**, thao tác tương tự bài đó.

Chỉ sử dụng các thao tác `merge` và `split` persistent.

## Bài tập luyện tập gợi ý

1.  [「Luogu P3919」Persistent Array (Bài mẫu)](https://www.luogu.com.cn/problem/P3919)

2.  [「Codeforces 702F」T-shirt](http://codeforces.com/problemset/problem/702/F)

3.  [「Luogu P5055」Cây cân bằng văn nghệ persistent](https://www.luogu.com.cn/problem/P5055)

4.  [「Luogu P5350」Dãy số](https://www.luogu.com.cn/problem/P5350)
