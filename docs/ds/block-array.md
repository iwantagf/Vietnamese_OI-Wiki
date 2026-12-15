## Xây dựng mảng chia khối

Mảng chia khối (Block Array), tức là chia một mảng thành nhiều khối, thông tin trong mỗi khối được lưu trữ tổng thể, nếu khi truy vấn gặp phải các khối không nguyên vẹn ở hai đầu thì truy vấn trực tiếp bằng vét cạn. Thông thường, độ dài của mỗi khối là $O(\sqrt{n})$. Để phân tích chi tiết, có thể đọc bài viết *«Sơ thám thuật toán chia khối kích thước phi truyền thống»* (《非常规大小分块算法初探》) của Từ Minh Khoan trong tuyển tập bài báo Đội tuyển quốc gia năm 2017.

Dưới đây là một đoạn mã khởi tạo mảng chia khối.

???+ note "Cài đặt"
    ```cpp
    num = sqrt(n);
    for (int i = 1; i <= num; i++)
      st[i] = n / num * (i - 1) + 1, ed[i] = n / num * i;
    ed[num] = n;
    for (int i = 1; i <= num; i++) {
      for (int j = st[i]; j <= ed[i]; j++) {
        belong[j] = i;
      }
      size[i] = ed[i] - st[i] + 1;
    }
    ```

Trong đó `st[i]` và `ed[i]` là điểm bắt đầu và kết thúc của khối, `size[i]` là kích thước của khối.

## Lưu trữ và cập nhật thông tin trong khối

### Ví dụ 1: [Phép thuật của Giáo chủ](https://www.luogu.com.cn/problem/P2801)

Có hai loại thao tác:

1.  Cộng thêm $z$ vào mỗi số trong đoạn $[x,y]$;
2.  Truy vấn số lượng các số lớn hơn hoặc bằng $z$ trong đoạn $[x,y]$.

Để truy vấn số lượng phần tử lớn hơn hoặc bằng một giá trị cho trước trong khối, ta cần dùng mảng `t` để sắp xếp các phần tử trong khối, còn `a` là mảng ban đầu (chưa sắp xếp). Khi cập nhật cả khối, ta sử dụng cách tương tự kỹ thuật gắn nhãn vĩnh viễn (Persistent Lazy Tag), dùng mảng `delta` để lưu giá trị hiện tại được cộng chung cho cả khối. Gọi $q$ là tổng số lần thao tác truy vấn và cập nhật, khi đó độ phức tạp thời gian là $O(q\sqrt{n}\log n)$.

Dùng mảng `delta` để ghi lại lượng tăng tổng thể của mỗi khối.

???+ note "Cài đặt"
    ```cpp
    void Sort(int k) {
      for (int i = st[k]; i <= ed[k]; i++) t[i] = a[i];
      sort(t + st[k], t + ed[k] + 1);
    }
    
    void Modify(int l, int r, int c) {
      int x = belong[l], y = belong[r];
      if (x == y)  // Nếu đoạn nằm trong cùng một khối thì cập nhật trực tiếp
      {
        for (int i = l; i <= r; i++) a[i] += c;
        Sort(x);
        return;
      }
      for (int i = l; i <= ed[x]; i++) a[i] += c;  // Cập nhật trực tiếp phần đầu
      for (int i = st[y]; i <= r; i++) a[i] += c;  // Cập nhật trực tiếp phần cuối
      for (int i = x + 1; i < y; i++)
        delta[i] += c;  // Gắn nhãn tổng thể cho các khối ở giữa
      Sort(x);
      Sort(y);
    }
    
    int Answer(int l, int r, int c) {
      int ans = 0, x = belong[l], y = belong[r];
      if (x == y) {
        for (int i = l; i <= r; i++)
          if (a[i] + delta[x] >= c) ans++;
        return ans;
      }
      for (int i = l; i <= ed[x]; i++)
        if (a[i] + delta[x] >= c) ans++;
      for (int i = st[y]; i <= r; i++)
        if (a[i] + delta[y] >= c) ans++;
      for (int i = x + 1; i <= y - 1; i++)
        ans +=
            ed[i] - (lower_bound(t + st[i], t + ed[i] + 1, c - delta[i]) - t) + 1;
      // Dùng lower_bound tìm vị trí số đầu tiên lớn hơn hoặc bằng c trong mỗi khối
      // nguyên vẹn ở giữa
      return ans;
    }
    ```

### Ví dụ 2: Con thuyền đêm lạnh (寒夜方舟)

Có hai loại thao tác:

1.  Gán tất cả các số trong đoạn $[x,y]$ thành $z$;
2.  Truy vấn số lượng các số nhỏ hơn hoặc bằng $z$ trong đoạn $[x,y]$.

Dùng mảng `delta` để ghi lại giá trị hiện tại mà mỗi khối được gán đồng loạt. Khi không có nhãn gán cả khối, ta dùng một giá trị đặc biệt (như `0x3f3f3f3f3f3f3f3fll`) để biểu thị. Trước khi truy vấn các khối lẻ ở hai đầu, cần thực hiện `pushdown` để đẩy thông tin lưu trong khối xuống từng phần tử. Sau khi gán giá trị nhớ `sort` lại một lượt. Các phần còn lại tương tự bài trên.

???+ note "Cài đặt"
    ```cpp
    void Sort(int k) {
      for (int i = st[k]; i <= ed[k]; i++) t[i] = a[i];
      sort(t + st[k], t + ed[k] + 1);
    }
    
    void PushDown(int x) {
      if (delta[x] != 0x3f3f3f3f3f3f3f3fll)  // Dùng giá trị này để đánh dấu khối
                                             // chưa bị gán đồng loạt
        for (int i = st[x]; i <= ed[x]; i++) a[i] = t[i] = delta[x];
      delta[x] = 0x3f3f3f3f3f3f3f3fll;
    }
    
    void Modify(int l, int r, int c) {
      int x = belong[l], y = belong[r];
      PushDown(x);
      if (x == y) {
        for (int i = l; i <= r; i++) a[i] = c;
        Sort(x);
        return;
      }
      PushDown(y);
      for (int i = l; i <= ed[x]; i++) a[i] = c;
      for (int i = st[y]; i <= r; i++) a[i] = c;
      Sort(x);
      Sort(y);
      for (int i = x + 1; i < y; i++) delta[i] = c;
    }
    
    int Binary_Search(int l, int r, int c) {
      int ans = l - 1, mid;
      while (l <= r) {
        mid = (l + r) / 2;
        if (t[mid] <= c)
          ans = mid, l = mid + 1;
        else
          r = mid - 1;
      }
      return ans;
    }
    
    int Answer(int l, int r, int c) {
      int ans = 0, x = belong[l], y = belong[r];
      PushDown(x);
      if (x == y) {
        for (int i = l; i <= r; i++)
          if (a[i] <= c) ans++;
        return ans;
      }
      PushDown(y);
      for (int i = l; i <= ed[x]; i++)
        if (a[i] <= c) ans++;
      for (int i = st[y]; i <= r; i++)
        if (a[i] <= c) ans++;
      for (int i = x + 1; i <= y - 1; i++) {
        if (0x3f3f3f3f3f3f3f3fll == delta[i])
          ans += Binary_Search(st[i], ed[i], c) - st[i] + 1;
        else if (delta[i] <= c)
          ans += size[i];
      }
      return ans;
    }
    ```

## Bài tập

1.  [Cập nhật điểm, truy vấn đoạn](https://loj.ac/problem/130)
2.  [Cập nhật đoạn, truy vấn đoạn](https://loj.ac/problem/132)
3.  [【Mẫu】Segment Tree 2](https://www.luogu.com.cn/problem/P3373)
4.  [「Ynoi2019 模拟赛」Yuno loves sqrt technology III](https://www.luogu.com.cn/problem/P5048)
5.  [「Violet」Bồ công anh](https://www.luogu.com.cn/problem/P4168)
6.  [Làm thơ](https://www.luogu.com.cn/problem/P4135)
