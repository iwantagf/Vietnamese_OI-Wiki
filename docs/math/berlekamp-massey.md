author: AntiLeaf

Thuật toán Berlekamp–Massey là một thuật toán dùng để tìm công thức truy hồi ngắn nhất của một dãy số. Cho một dãy số có độ dài $n$, nếu công thức truy hồi ngắn nhất của nó có bậc là $m$, thì thuật toán Berlekamp–Massey có thể tìm ra công thức truy hồi ngắn nhất cho mọi tiền tố của dãy số trong thời gian $O(nm)$. Trong trường hợp xấu nhất $m = O(n)$, do đó độ phức tạp xấu nhất của thuật toán là $O(n^2)$.

### Định nghĩa

Định nghĩa một công thức truy hồi của dãy số $\{a_0 \dots a_{n - 1} \}$ là một dãy $\{r_0\dots r_m\}$ thỏa mãn:

$\sum_{j = 0} ^ m r_j a_{i - j} = 0, \forall i \ge m$

trong đó $r_0 = 1$. $m$ được gọi là **bậc** của công thức truy hồi đó.

Công thức truy hồi ngắn nhất của dãy số $\{a_i\}$ chính là công thức truy hồi có bậc nhỏ nhất.

### Cách làm

Hơi khác một chút so với định nghĩa ở trên, ở đây ta định nghĩa một dãy hệ số truy hồi mới $\{f_0 \dots f_{m - 1}\}$ thỏa mãn:

$a_i = \sum_{j = 0} ^ {m - 1} f_j a_{i - j - 1}, \forall i \ge m$

Dễ thấy $f_i = -r_{i + 1}$, và bậc $m$ cũng giống như định nghĩa trước đó.

Chúng ta có thể tìm công thức truy hồi một cách tăng dần, xét lần lượt từng phần tử của $\{a_i\}$ và điều chỉnh các hệ số truy hồi $\{f_i\}$ khi kết quả truy hồi bị sai. Để thuận tiện, sau đây ta ký hiệu công thức truy hồi ngắn nhất của $i$ phần tử đầu tiên là $F_i = \{f_{i, j}\}$.

Hiển nhiên ban đầu ta có $F_0 = \{\}$. Giả sử hệ số truy hồi $F_{i - 1}$ đúng với $i - 1$ phần tử đầu tiên của dãy $\{a_i\}$, khi đó đối với phần tử thứ $i$ sẽ có hai trường hợp:

1.  Hệ số truy hồi cũng đúng với $a_i$, khi đó không cần điều chỉnh, chỉ cần gán $F_i = F_{i - 1}$.
2.  Hệ số truy hồi không đúng với $a_i$, khi đó cần điều chỉnh $F_{i - 1}$ để thu được $F_i$ mới.

Đặt $\Delta_i = a_i - \sum_{j = 0} ^ m f_{i - 1, j} a_{i - j - 1}$, tức là độ chênh lệch giữa $a_i$ và kết quả truy hồi của $F_{i - 1}$.

Nếu đây là lần đầu tiên sửa đổi hệ số truy hồi, điều đó có nghĩa là $a_i$ là phần tử khác $0$ đầu tiên trong dãy. Khi đó chỉ cần gán $F_i$ là $i$ số $0$, hiển nhiên đây là một công thức truy hồi ngắn nhất hợp lệ.

Ngược lại, gọi $k$ là số phần tử của $\{a_i\}$ đã được xét ở lần sửa đổi hệ số truy hồi trước đó. Nếu tồn tại một dãy $G = \{g_0 \dots g_{m' - 1}\}$ thỏa mãn:

$\sum_{j = 0} ^ {m' - 1} g_j a_{i' - j - 1} = 0, \forall i' \in [m', i)$

và $\sum_{j = 0} ^ {m' - 1} g_j a_{i - j - 1} = \Delta_i$, thì không khó để nhận thấy sau khi cộng từng phần tử tương ứng của $F_k$ và $G$ lại với nhau, ta sẽ thu được một hệ số truy hồi $F_i$ hợp lệ.

Xét cách xây dựng $G$. Một phương án xây dựng khả thi là đặt:

$G = \{0, 0, \dots, 0, \frac{\Delta_i}{\Delta_k}, -\frac{\Delta_i}{\Delta_k}F_{k-1}\}$

trong đó phía trước có tổng cộng $i - k - 1$ số $0$, và $-\frac{\Delta_i}{\Delta_k} F_{k-1}$ ở cuối biểu thị việc nhân từng phần tử của $F_{k-1}$ với $-\frac{\Delta_i}{\Delta_k}$ rồi nối vào sau dãy.

Không khó để kiểm chứng rằng lúc này $\sum_{j = 0} ^ {m' - 1} g_j a_{i - j - 1} = \Delta_k \frac{\Delta_i}{\Delta_k} = \Delta_i$, do đó cách xây dựng này tạo ra một dãy $G$ hợp lệ. Ta chỉ cần gán $F_i$ bằng kết quả cộng từng phần tử của $F_k$ và $G$.

Nếu cần tìm công thức truy hồi $\{r_i\}$ theo đúng định nghĩa ban đầu, chỉ cần lấy số đối của toàn bộ $\{f_j\}$ rồi chèn $r_0 = 1$ vào đầu dãy.

Từ quy trình thuật toán trên có thể thấy, nếu công thức truy hồi ngắn nhất của dãy số có bậc là $m$, thì độ phức tạp của thuật toán là $O(nm)$. Trong trường hợp xấu nhất $m = O(n)$, nên độ phức tạp xấu nhất của thuật toán là $O(n^2)$.

Khi cài đặt thuật toán, do mỗi lần điều chỉnh hệ số truy hồi ta chỉ cần dùng đến hệ số truy hồi $F_k$ ở lần điều chỉnh trước đó, nên nếu chỉ cần tìm công thức truy hồi ngắn nhất của cả dãy số, ta có thể chỉ lưu trữ hệ số truy hồi hiện tại và hệ số truy hồi ở lần điều chỉnh trước, với độ phức tạp không gian là $O(n)$.

??? note "Cài đặt tham khảo"
    ```cpp
    vector<int> berlekamp_massey(const vector<int> &a) {
      vector<int> v, last;  // v is the answer, 0-based, p is the modulus
      int k = -1, delta = 0;
    
      for (int i = 0; i < (int)a.size(); i++) {
        int tmp = 0;
        for (int j = 0; j < (int)v.size(); j++)
          tmp = (tmp + (long long)a[i - j - 1] * v[j]) % p;
    
        if (a[i] == tmp) continue;
    
        if (k < 0) {
          k = i;
          delta = (a[i] - tmp + p) % p;
          v = vector<int>(i + 1);
    
          continue;
        }
    
        vector<int> u = v;
        int val = (long long)(a[i] - tmp + p) * power(delta, p - 2) % p;
    
        if (v.size() < last.size() + i - k) v.resize(last.size() + i - k);
    
        (v[i - k - 1] += val) %= p;
    
        for (int j = 0; j < (int)last.size(); j++) {
          v[i - k + j] = (v[i - k + j] - (long long)val * last[j]) % p;
          if (v[i - k + j] < 0) v[i - k + j] += p;
        }
    
        if ((int)u.size() - i < (int)last.size() - k) {
          last = u;
          k = i;
          delta = a[i] - tmp;
          if (delta < 0) delta += p;
        }
      }
    
      for (auto &x : v) x = (p - x) % p;
      v.insert(v.begin(), 1);
    
      return v;  // $\forall i, \sum_{j = 0} ^ m a_{i - j} v_j = 0$
    }
    ```

Thuật toán Berlekamp–Massey cơ bản giải quyết bài toán tìm công thức truy hồi ngắn nhất của dãy số hữu hạn phần tử. Nếu dãy cần tìm công thức truy hồi có vô hạn phần tử, nhưng đã biết cận trên $m$ của bậc công thức truy hồi ngắn nhất, thì chỉ cần lấy $2m$ phần tử đầu tiên của dãy là có thể tìm được công thức truy hồi ngắn nhất của cả dãy. (Lược bỏ chứng minh)

### Ứng dụng

Do độ ổn định số học của thuật toán Berlekamp–Massey khá kém, nó ít khi được sử dụng khi xử lý các bài toán số thực. Để thuận tiện cho việc trình bày, sau đây đều giả sử các phép toán được thực hiện trên hệ thặng dư của một số nguyên tố $p$ nào đó.

#### Tìm công thức truy hồi ngắn nhất của dãy vector hoặc dãy ma trận

Nếu cần tìm công thức truy hồi ngắn nhất của dãy vector $\boldsymbol{v}_i$, giả sử số chiều của vector là $n$, ta có thể chọn ngẫu nhiên một vector hàng $n$ chiều $\mathbf u^T$ và tính công thức truy hồi ngắn nhất của dãy vô hướng $\{\boldsymbol{u}^T\boldsymbol{v}_i\}$. Theo bổ đề Schwartz–Zippel, công thức truy hồi ngắn nhất của hai dãy này giống nhau với xác suất ít nhất là $1 - \frac n p$.

Tìm công thức truy hồi ngắn nhất của dãy ma trận $\{A_i\}$ cũng tương tự: giả sử kích thước ma trận là $n \times m$, ta chỉ cần chọn ngẫu nhiên một vector hàng $1 \times n$ là $\mathbf u^T$ và một vector cột $m \times 1$ là $\boldsymbol{v}$, rồi tính công thức truy hồi ngắn nhất của dãy vô hướng $\{\boldsymbol{u}^T A_i \boldsymbol{v}\}$. Theo bổ đề Schwartz–Zippel, ta cũng có xác suất hai công thức truy hồi này giống nhau ít nhất là $1 - \frac{n + m} p$.

#### Tối ưu hóa lũy thừa nhanh ma trận

Giả sử $\boldsymbol{f}_i$ là một vector cột $n$ chiều và phép chuyển trạng thái thỏa mãn $\boldsymbol{f}_i = A \boldsymbol{f}_{i - 1}$, khi đó có thể thấy $\{\boldsymbol{f}_i\}$ là một dãy vector truy hồi tuyến tính có bậc không vượt quá $n$. (Lược bỏ chứng minh)

Ta có thể tính trực tiếp $\boldsymbol{f}_0 \dots \boldsymbol{f}_{2n - 1}$, sau đó dùng cách làm đã đề cập ở trên để tìm công thức truy hồi ngắn nhất của $\{\boldsymbol{f}_i\}$, rồi gọi thuật toán [Truy hồi tuyến tính thuần nhất hệ số hằng](./poly/linear-recurrence.md).

Nếu vector cần tìm là $\boldsymbol{f}_m$, thì độ phức tạp của thuật toán là $O(n^3 + n\log n \log m)$. Nếu $A$ là một ma trận thưa chỉ có $k$ phần tử khác $0$, độ phức tạp có thể giảm xuống còn $O(nk + n\log n \log m)$. Tuy nhiên, vì thuật toán cần ít nhất $O(nk)$ thời gian tiền xử lý, trong trường hợp không quá gắt gao về thời gian ta cũng có thể dùng thuật toán truy hồi tuyến tính $O(n^2 \log m)$, độ phức tạp cũng hoàn toàn chấp nhận được.

#### Tìm đa thức tối tiểu của ma trận

Đa thức tối tiểu của ma trận vuông $A$ là đa thức $f$ có bậc nhỏ nhất và thỏa mãn $f(A) = 0$.

Thực chất đa thức tối tiểu chính là công thức truy hồi nhỏ nhất của $\{A^i\}$, nên chỉ cần gọi trực tiếp thuật toán Berlekamp–Massey là được. Nếu $A$ là ma trận vuông cấp $n$, thì hiển nhiên bậc của đa thức tối tiểu không vượt quá $n$.

Nút thắt cổ chai nằm ở việc tính $A^i$, vì nếu mỗi lần đều thực hiện nhân ma trận trực tiếp thì độ phức tạp sẽ lên tới $O(n^4)$. Tuy nhiên, để ý rằng khi tìm công thức truy hồi ngắn nhất của dãy ma trận, thực chất ta chỉ tìm công thức truy hồi ngắn nhất của $\{\boldsymbol{u}^T A^i \boldsymbol{v}\}$, do đó ta chỉ cần tính $A^i \boldsymbol{v}$ là đủ.

Giả sử $A$ có $k$ phần tử khác $0$, thì độ phức tạp là $O(kn + n^2)$.

#### Tính định thức của ma trận thưa

Nếu tìm được đa thức đặc trưng của ma trận vuông $A$, thì hệ số tự do nhân với $(-1)^n$ chính là định thức. Tuy nhiên, đa thức tối tiểu không nhất thiết phải là đa thức đặc trưng.

Thực tế, nếu nhân $A$ với một ma trận đường chéo ngẫu nhiên $B$, thì đa thức tối tiểu của $AB$ có xác suất ít nhất là $1 - \frac {2n^2 - n} p$ chính là đa thức đặc trưng. Cuối cùng chỉ cần chia cho $\text{det}\;B$ là xong.

Giả sử $A$ là ma trận vuông cấp $n$ và có $k$ phần tử khác $0$, thì độ phức tạp là $O(kn + n ^ 2)$.

#### Tìm hạng của ma trận thưa

Giả sử $A$ là một ma trận cỡ $n\times m$, trước tiên chọn ngẫu nhiên một ma trận đường chéo $P$ cỡ $n\times n$ và một ma trận đường chéo $Q$ cỡ $m\times m$, sau đó tính đa thức tối tiểu của $P A Q A^T P$.

Thực ra không cần gọi phép nhân ma trận, vì khi tìm đa thức tối tiểu ta cần nhân $P A Q A^T P$ với một vector, nên ta chỉ cần lần lượt nhân các ma trận này vào vector đó là được. Đáp án chính là bậc còn lại của đa thức tối tiểu sau khi chia bỏ tất cả các nhân tử $x$.

Giả sử $A$ có $k$ phần tử khác $0$ và $n \le m$, thì độ phức tạp là $O(kn + n ^ 2)$.

#### Giải hệ phương trình thưa

**Bài toán**: Cho $A \mathbf x = \mathbf b$, trong đó $A$ là một ma trận thưa **đủ hạng** cỡ $n \times n$, $\mathbf b$ và $\mathbf x$ là các vector cột $n\times 1$. Đã biết $A, \mathbf b$, cần giải tìm $x$ với độ phức tạp nhỏ hơn $n^\omega$.

**Cách làm**: Hiển nhiên $\mathbf x = A^{-1} \mathbf b$. Nếu ta tìm được công thức truy hồi nhỏ nhất $\{r_0 \dots r_{m - 1}\}$ ($m \le n$) của $\{A^i \mathbf b\}$ ($i \ge 0$), thì ta có kết luận:

$A^{-1} \mathbf b = -\frac 1 {r_{m - 1}} \sum_{i = 0} ^ {m - 2} A^i \mathbf b r_{m - 2 - i}$

(Lược bỏ chứng minh)

Vì $A$ là ma trận thưa, ta chỉ cần tính truy hồi trực tiếp theo định nghĩa để ra $\mathbf b \dots A^{2n - 1} \mathbf b$.

Tương tự, giả sử trong $A$ có $k$ phần tử khác $0$, thì độ phức tạp là $O(kn + n^2)$.

??? note "Cài đặt tham khảo"
    ```cpp
    vector<int> solve_sparse_equations(const vector<tuple<int, int, int>> &A,
                                       const vector<int> &b) {
      int n = (int)b.size();  // 0-based
    
      vector<vector<int>> f({b});
    
      for (int i = 1; i < 2 * n; i++) {
        vector<int> v(n);
        auto &u = f.back();
    
        for (auto [x, y, z] : A)  // [x, y, value]
          v[x] = (v[x] + (long long)u[y] * z) % p;
    
        f.push_back(v);
      }
    
      vector<int> w(n);
      mt19937 gen;
      for (auto &x : w) x = uniform_int_distribution<int>(1, p - 1)(gen);
    
      vector<int> a(2 * n);
      for (int i = 0; i < 2 * n; i++)
        for (int j = 0; j < n; j++) a[i] = (a[i] + (long long)f[i][j] * w[j]) % p;
    
      auto c = berlekamp_massey(a);
      int m = (int)c.size();
    
      vector<int> ans(n);
    
      for (int i = 0; i < m - 1; i++)
        for (int j = 0; j < n; j++)
          ans[j] = (ans[j] + (long long)c[m - 2 - i] * f[i][j]) % p;
    
      int inv = power(p - c[m - 1], p - 2);
    
      for (int i = 0; i < n; i++) ans[i] = (long long)ans[i] * inv % p;
    
      return ans;
    }
    ```

### Bài tập ví dụ

1.  [LibreOJ #163. Phép khử Gauss 2](https://loj.ac/p/163)
2.  [ICPC2021 Đài Bắc Gym103443E. Composition with Large Red Plane, Yellow, Black, Gray, and Blue](https://codeforces.com/gym/103443/problem/E)
