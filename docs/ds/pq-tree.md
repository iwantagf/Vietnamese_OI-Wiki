author: isdanni,xyf007

Cây PQ là một cấu trúc dữ liệu dựa trên cây, biểu diễn một tập hợp các hoán vị trên một nhóm phần tử, được Kellogg S. Booth và George S. Lueker phát hiện và đặt tên vào năm 1976 nhằm giải quyết bài toán sau:

> Cho $m$ tập hợp $S_i$, bạn cần tìm một hoán vị của $1\sim n$ sao cho các phần tử trong mỗi tập hợp đều nằm kề nhau.

Cây PQ có thể được xây dựng trong thời gian $O(n+\sum|S_i|)$. Phương pháp xây dựng được giới thiệu trong bài viết này có độ phức tạp thời gian là $O(nm)$.

## Định nghĩa

Cây PQ có ba loại nút: **nút lá**, **nút P** và **nút Q**. Trong đó, nút lá đại diện cho một phần tử trong hoán vị, nút P biểu thị các nút con của nó có thể sắp xếp tùy ý, còn nút Q biểu thị thứ tự các nút con của nó có thể đảo ngược. Mọi nút không phải lá đều là một trong hai loại nút P hoặc nút Q. Nút P có ít nhất 2 nút con, nút Q có ít nhất 3 nút con.  
Theo định nghĩa của các nút, bản thân cây PQ đại diện cho **tất cả** các phương án hợp lệ, và phép duyệt tiền thứ tự của nó chính là một trong số đó.  
Hình dưới đây là một cây PQ.  
![](./images/pq-tree-1.svg)  
Phép duyệt tiền thứ tự của nó là 1,2,3,4,5 đại diện cho một phương án hợp lệ. Nếu sắp xếp lại các nút con của nút P thành 4,2,3, ta thu được một phương án hợp lệ khác là 1,4,2,3,5. Giữ nguyên thứ tự nút con của nút P và đảo ngược thứ tự nút con của nút Q, ta thu được một phương án hợp lệ khác là 5,3,2,4,1.

## Xây dựng

**Cây PQ sử dụng biểu diễn con - anh em.**

Chúng ta xây dựng cây PQ theo cách tăng dần.

Trước tiên, dựng một cây có gốc là nút P, gồm tổng cộng $n$ nút con lần lượt là $1,2,\ldots,n$, đại diện cho cây PQ khi chưa có bất kỳ ràng buộc nào. Khi các ràng buộc được thêm vào liên tục, ta liên tục chỉnh sửa cây này.

Khi thêm một tập hợp ràng buộc mới $S$, ta đánh dấu tất cả các nút lá thuộc tập hợp này là **màu đen**, các nút lá không nằm trong tập hợp này là **màu trắng**. Đối với mọi nút không phải lá, nếu tất cả nút con của nó đều là màu đen, đánh dấu nó là màu đen; nếu tất cả nút con của nó đều là màu trắng, đánh dấu nó là màu trắng; ngược lại đánh dấu nó là **màu xám**. Trong các hình bên dưới, nút đen, nút trắng, nút xám lần lượt được biểu diễn bằng màu đen, màu xám, và nửa đen nửa xám. Hình tròn và hình chữ nhật lần lượt biểu diễn nút P và nút Q, hình tam giác biểu diễn cây con.

Chúng ta yêu cầu các nút trong cây PQ được sắp xếp theo màu sắc.

### Phương pháp từ dưới lên

Cây con nhỏ nhất chứa tất cả các nút đen được gọi là **cây con liên quan**, gốc của cây con liên quan (không nhất thiết là gốc của toàn bộ cây) được gọi là **gốc liên quan**.

Quá trình thêm một ràng buộc được gọi là reduction. Một lần reduction chia làm hai giai đoạn: giai đoạn nổi bọt và giai đoạn rút gọn.

#### Giai đoạn nổi bọt

Giai đoạn nổi bọt chỉ xử lý cây con liên quan. Ta đánh dấu tất cả các nút trong cây con liên quan là màu đen hoặc màu xám, và tính số lượng nút con liên quan mà mỗi nút sở hữu. Để thực hiện quá trình này một cách hiệu quả, ta xử lý cây con liên quan từ lá lên gốc. Điều này đòi hỏi phải lưu lại nút cha của mỗi đỉnh, nhưng trong giai đoạn rút gọn ta thường xuyên phải sửa đổi nút cha của một đỉnh. Để xây dựng trong thời gian tuyến tính, chỉ các nút con của nút P và **nút con cuối cùng của nút Q** luôn lưu đúng nút cha. Đối với các nút con khác của nút Q, trong giai đoạn nổi bọt ta dùng nút cha của nút con cuối cùng để cập nhật nút cha cho chúng.

Khi gặp một nút ở giữa, kiểm tra xem nút anh em của nó đã có nút cha hợp lệ chưa. Nếu chưa, đánh dấu nút hiện tại là **bị chặn**. Nếu nút anh em của nó sau đó có nút cha hợp lệ, sửa lại nút cha của nút này và bỏ đánh dấu. Nếu khi kết thúc giai đoạn nổi bọt vẫn còn một đoạn liên tiếp các nút bị chặn (như trường hợp Q3 bên dưới), một «nút giả» không có nút cha sẽ trở thành nút cha của khối đó và bị loại bỏ trong giai đoạn rút gọn.

#### Giai đoạn rút gọn

Giai đoạn rút gọn dùng một hàng đợi để xử lý các nút. Trước tiên đưa tất cả các nút lá nằm trong ràng buộc vào hàng đợi. Mỗi lần lấy nút $u$ ở đầu hàng đợi ra và xử lý. Nếu nút cha của $u$ cũng là nút nằm trong cây con liên quan, thì đưa $\mathit{fa}_u$ vào hàng đợi.  
Với mỗi nút $u$, ta xét từng trường hợp. Nếu không thuộc bất kỳ trường hợp nào trong số đó thì vô nghiệm.

##### Nút lá

Đánh dấu $u$ là màu đen.

##### Nút P

Nếu tất cả nút con đều là màu đen, đánh dấu $u$ là màu đen.  
![](./images/pq-tree-2.svg)  
![](./images/pq-tree-3.svg)

Nếu $u$ có cả nút con màu đen và nút con màu trắng, và $u$ là gốc liên quan, thì tạo mới một nút P là $v$ làm gốc của tất cả các nút con màu đen của nó.  
![](./images/pq-tree-4.svg)  
![](./images/pq-tree-5.svg)

Nếu $u$ có cả nút con màu đen và nút con màu trắng, và $u$ không phải là gốc liên quan, thì thực hiện các thao tác sau:

-   Tạo mới một nút P là $f$ làm gốc của tất cả các nút con màu đen.
-   Tạo mới một nút P là $e$ làm gốc của tất cả các nút con màu trắng.
-   Nếu $e$ (và/hoặc $f$) chỉ có một nút con, thì không tạo nút mới mà gán trực tiếp $e$ (và/hoặc $f$) thành nút con đó.
-   Đổi $u$ thành nút Q và đặt các nút con của nó là $e$ và $f$, đánh dấu nó là màu xám.

Lưu ý rằng theo định nghĩa trước đó, nút Q có ít nhất 3 nút con, do đó ta coi $u$ ở đây như một «nút giả» và tiếp tục xử lý nó ở phía sau.  
![](./images/pq-tree-6.svg)  
![](./images/pq-tree-7.svg)

Nếu $u$ có một nút con màu xám $p$, và $u$ là gốc liên quan, thì tạo mới một nút P là $v$ làm gốc của tất cả các nút con màu đen của nó, đặt nút anh em của $v$ là nút con màu đen cuối cùng của $p$, sau đó đặt $v$ làm nút con cuối cùng của $p$.  
![](./images/pq-tree-8.svg)  
![](./images/pq-tree-9.svg)

Nếu $u$ có một nút con màu xám $p$, và $u$ không phải là gốc liên quan, thì thực hiện các thao tác sau:

-   Tạo mới một nút P là $f$ làm gốc của tất cả các nút con màu đen.
-   Tạo mới một nút P là $e$ làm gốc của tất cả các nút con màu trắng.
-   Nếu $e$ (và/hoặc $f$) chỉ có một nút con, thì không tạo nút mới mà gán trực tiếp $e$ (và/hoặc $f$) thành nút con đó.
-   Đặt nút anh em của $e$ là nút con màu trắng cuối cùng của $p$, sau đó đặt $e$ làm nút con cuối cùng của $p$.
-   Đặt nút anh em của $f$ là nút con màu đen cuối cùng của $p$, sau đó đặt $f$ làm nút con cuối cùng của $p$.

![](./images/pq-tree-10.svg)  
![](./images/pq-tree-11.svg)

Nếu $u$ có đúng hai nút con màu xám $p_1,p_2$, thì thực hiện các thao tác sau:

-   Tạo mới một nút P là $f$ làm gốc của tất cả các nút con màu đen.
-   Nếu $f$ chỉ có một nút con, thì không tạo nút mới mà gán trực tiếp $f$ thành nút con đó.
-   Đặt nút anh em của nút con màu đen cuối cùng của $p_1$ là $f$.
-   Đặt nút anh em của $f$ là nút con màu đen cuối cùng của $p_2$.
-   Đặt nút con cuối cùng của $p_2$ là nút con màu trắng cuối cùng của $p_2$.

Có thể thấy như vậy $p_2$ đã được gộp vào trong $p_1$.  
![](./images/pq-tree-12.svg)  
![](./images/pq-tree-13.svg)

##### Nút Q

Nếu $u$ chỉ có các nút con màu đen, thì đánh dấu $u$ thành màu đen.  
![](./images/pq-tree-14.svg)  
![](./images/pq-tree-15.svg)

Nếu $u$ có một nút con màu xám $p$, và tất cả các nút con có cùng nhãn đều xuất hiện liên tiếp, thì thực hiện các thao tác như sau:

-   Gọi $p_f$ là nút con màu đen cuối cùng của $p$, $p_e$ là nút con màu trắng cuối cùng của $p$, $f$ là nút anh em màu đen của $p$, $e$ là nút anh em màu trắng của $p$.
-   Đặt nút anh em của $f$ là $p_f$, nút anh em của $e$ là $p_e$.
-   Nếu $p$ không có nút anh em màu trắng hoặc không có nút anh em màu đen, đặt nút con cuối cùng của $u$ thành nút con cuối cùng của $p$.
-   Xóa $p$.

![](./images/pq-tree-16.svg)  
![](./images/pq-tree-17.svg)

Nếu $u$ có đúng hai nút con màu xám $p_1,p_2$, và tất cả các nút con có cùng nhãn đều xuất hiện liên tiếp, thì chỉ cần thực hiện thao tác như trường hợp trên cho cả $p_1,p_2$.  
![](./images/pq-tree-18.svg)  
![](./images/pq-tree-19.svg)

Phương pháp xây dựng này có trong bài báo gốc, nhưng việc cài đặt khá bất tiện.

### Phương pháp từ trên xuống

Hiện nay các cài đặt trong OI đa số sử dụng phương pháp này. Thực chất phương pháp tương tự nhau, các trường hợp xuất hiện bên dưới về cơ bản đều có thể tìm thấy ở phía trên.

Lưu ý rằng theo quá trình tô màu trước đó, tất cả các đỉnh màu đen và màu trắng đều đã thỏa mãn điều kiện, do đó ta **chỉ cần xử lý các nút màu xám**.

#### Nút P

-   Nếu $u$ có nhiều hơn hai nút con màu xám, vô nghiệm.
-   Nếu $u$ chỉ có một nút con màu xám, và không có nút con màu đen, đệ quy xử lý nút con màu xám đó.
-   Ngược lại, trước tiên xóa sạch các nút con của $u$, rồi thêm vào tất cả các nút con màu trắng. Tạo mới một nút Q là $q_1$ và cho làm nút con của $u$. Thêm vào $q_1$ tất cả các nút con màu xám. Tạo mới một nút P là $p$ làm gốc của tất cả các nút con màu đen, chèn $p$ vào chính giữa $q_1$. (Tương ứng với tất cả các trường hợp của nút P trong phương pháp từ dưới lên.)

Lưu ý rằng chúng ta sẽ yêu cầu hai nút màu xám có phần màu trắng nằm toàn bộ ở bên trái và phần màu đen nằm toàn bộ ở bên phải (hoặc ngược lại), do đó ta cần cài đặt một hàm tách `split` có thể tách các đỉnh của cây con này thành phần đen và phần trắng, đồng thời giữ lại **tất cả các khả năng** của các nút trong cây con được tách ra.

#### Nút Q

-   Tìm vị trí $l,r$ của nút không phải màu trắng nằm ngoài cùng bên trái và ngoài cùng bên phải. Nếu trong đoạn $[l+1,r-1]$ có nút không phải màu đen thì vô nghiệm.
-   Nếu không có nút màu đen và chỉ có một nút màu xám, đệ quy xử lý nút màu xám này; ngược lại chỉ cần tách hai nút ở vị trí $l$ và $r$.

#### Hàm tách

Gọi đỉnh cần tách là $u$, ta muốn tách $u$ thành một rừng mà bên trái toàn là màu trắng, bên phải toàn là màu đen. Nếu $u$ không phải nút màu xám thì trả về trực tiếp cây con. Chỉ xét trường hợp nút màu xám.
Nếu $u$ là nút loại P:

-   Nếu $u$ có ít nhất hai nút con màu xám, thì vô nghiệm.
-   Ngược lại, bên trái là tất cả nút con màu trắng, ở giữa đệ quy xử lý nút con màu xám, bên phải là tất cả nút con màu đen. Lưu ý cần giữ lại mọi khả năng, do đó phải tạo mới hai nút P lần lượt làm gốc cho các nút con màu trắng và các nút con màu đen. (Tương ứng với trường hợp P4 của phương pháp từ dưới lên.)
-   Xóa $u$.

Nếu $u$ là nút loại Q:

-   Nếu cả thứ tự xuôi và thứ tự ngược đều không thỏa mãn trắng - xám - đen, thì vô nghiệm.
-   Nếu có ít nhất hai nút con màu xám, cũng vô nghiệm.
-   Ngược lại, chỉ cần đệ quy tách nút con màu xám.
-   Xóa $u$.

Cuối cùng xóa tất cả các nút dư thừa (các nút chỉ có một nút con).

## Cài đặt

```cpp
class PQTree {
 public:
  PQTree() {}

  void Init(int n) {
    n_ = n, rt_ = tot_ = n + 1;
    for (int i = 1; i <= n; i++) g_[rt_].emplace_back(i);
  }

  void Insert(const std::string &s) {
    s_ = s;
    Dfs0(rt_);
    Work(rt_);
    while (g_[rt_].size() == 1) rt_ = g_[rt_][0];
    Remove(rt_);
  }

  std::vector<int> ans() {
    DfsAns(rt_);
    return ans_;
  }

  ~PQTree() {}

 private:
  int n_, rt_, tot_, pool_[100001], top_, typ_[100001] /* 0-P 1-Q */,
      col_[100001] /* 0-black 1-white 2-grey */;
  std::vector<int> g_[100001], ans_;
  std::string s_;

  void Fail() {
    std::cout << "NO\n";
    std::exit(0);
  }

  int NewNode(int ty) {
    int x = top_ ? pool_[top_--] : ++tot_;
    typ_[x] = ty;
    return x;
  }

  void Delete(int u) { g_[u].clear(), pool_[++top_] = u; }

  void Dfs0(int u) {  // get color of each node
    if (u >= 1 && u <= n_) {
      col_[u] = s_[u] == '1';
      return;
    }
    bool c0 = false, c1 = false;
    for (auto &&v : g_[u]) {
      Dfs0(v);
      if (col_[v]) c1 = true;
      if (col_[v] != 1) c0 = true;
    }
    if (c0 && !c1)
      col_[u] = 0;
    else if (!c0 && c1)
      col_[u] = 1;
    else
      col_[u] = 2;
  }

  bool Check(const std::vector<int> &v) {
    int p2 = -1;
    for (int i = 0; i < static_cast<int>(v.size()); i++)
      if (col_[v[i]] == 2) {
        if (p2 != -1) return false;
        p2 = i;
      }
    if (p2 == -1)
      for (int i = 0; i < static_cast<int>(v.size()); i++)
        if (col_[v[i]]) {
          p2 = i;
          break;
        }
    for (int i = 0; i < p2; i++)
      if (col_[v[i]]) return false;
    for (int i = p2 + 1; i < static_cast<int>(v.size()); i++)
      if (col_[v[i]] != 1) return false;
    return true;
  }

  std::vector<int> Split(int u) {
    if (col_[u] != 2) return {u};
    std::vector<int> ng;
    if (typ_[u]) {  // Q
      if (!Check(g_[u])) {
        std::reverse(g_[u].begin(), g_[u].end());
        if (!Check(g_[u])) Fail();
      }
      for (auto &&v : g_[u])
        if (col_[v] != 2) {
          ng.emplace_back(v);
        } else {
          auto s = Split(v);
          ng.insert(ng.end(), s.begin(), s.end());
        }
    } else {  // P
      std::vector<int> son[3];
      for (auto &&x : g_[u]) son[col_[x]].emplace_back(x);
      if (son[2].size() > 1) Fail();
      if (!son[0].empty()) {
        int n0 = NewNode(0);
        g_[n0] = son[0];
        ng.emplace_back(n0);
      }
      if (!son[2].empty()) {
        auto s = Split(son[2][0]);
        ng.insert(ng.end(), s.begin(), s.end());
      }
      if (!son[1].empty()) {
        int n1 = NewNode(0);
        g_[n1] = son[1];
        ng.emplace_back(n1);
      }
    }
    Delete(u);
    return ng;
  }

  void Work(int u) {
    if (col_[u] != 2) return;
    if (typ_[u]) {  // Q
      int l = 1e9, r = -1e9;
      for (int i = 0; i < static_cast<int>(g_[u].size()); i++)
        if (col_[g_[u][i]]) checkmin(l, i), checkmax(r, i);
      for (int i = l + 1; i < r; i++)
        if (col_[g_[u][i]] != 1) Fail();
      if (l == r && col_[g_[u][l]] == 2) {
        Work(g_[u][l]);
        return;
      }
      std::vector<int> ng;
      for (int i = 0; i < l; i++) ng.emplace_back(g_[u][i]);
      auto s = Split(g_[u][l]);
      ng.insert(ng.end(), s.begin(), s.end());
      for (int i = l + 1; i < r; i++) ng.emplace_back(g_[u][i]);
      if (l != r) {
        s = Split(g_[u][r]);
        std::reverse(s.begin(), s.end());
        ng.insert(ng.end(), s.begin(), s.end());
      }
      for (int i = r + 1; i < static_cast<int>(g_[u].size()); i++)
        ng.emplace_back(g_[u][i]);
      g_[u] = ng;
    } else {  // P
      std::vector<int> son[3];
      for (auto &&x : g_[u]) son[col_[x]].emplace_back(x);
      if (son[1].empty() && son[2].size() == 1) {
        Work(son[2][0]);
        return;
      }
      g_[u].clear();
      if (son[2].size() > 2) Fail();
      g_[u] = son[0];
      int n1 = NewNode(1);
      g_[u].emplace_back(n1);
      if (son[2].size() >= 1) {
        auto s = Split(son[2][0]);
        g_[n1].insert(g_[n1].end(), s.begin(), s.end());
      }
      if (son[1].size()) {
        int n2 = NewNode(0);
        g_[n1].emplace_back(n2);
        g_[n2] = son[1];
      }
      if (son[2].size() >= 2) {
        auto s = Split(son[2][1]);
        std::reverse(s.begin(), s.end());
        g_[n1].insert(g_[n1].end(), s.begin(), s.end());
      }
    }
  }

  void Remove(int u) {  // remove the nodes with only one child
    for (auto &&v : g_[u]) {
      int tv = v;
      while (g_[tv].size() == 1) {
        int t = tv;
        tv = g_[tv][0];
        Delete(t);
      }
      v = tv, Remove(v);
    }
  }

  void DfsAns(int u) {
    if (u >= 1 && u <= n_) {
      ans_.emplace_back(u);
      return;
    }
    for (auto &&v : g_[u]) DfsAns(v);
  }
} T;
```

## Bài tập

-   [CF243E Matrix](https://codeforces.com/problemset/problem/243/E)
-   [CF1552I Organizing a Music Festival](https://codeforces.com/contest/1552/problem/I)

## Tài liệu tham khảo

-   Booth, Kellogg S. & Lueker, George S. (1976).["Testing for the consecutive ones property, interval graphs, and graph planarity using PQ-tree algorithms"](https://www.sciencedirect.com/science/article/pii/S0022000076800451?via%3Dihub).*[Journal of Computer and System Sciences](https://en.wikipedia.org/wiki/Journal_of_Computer_and_System_Sciences)*.**13**(3): 335–379.[doi](https://en.wikipedia.org/wiki/Doi_%28identifier%29):[10.1016/S0022-0000(76)80045-1](https://doi.org/10.1016%2FS0022-0000%2876%2980045-1).
-   [PQ Tree Algorithm and Consecutive Ones Problem](https://gregable.com/2008/11/pq-tree-algorithm.html)
-   [CF243E Matrix PQTree - RainAir's Blog](https://blog.aor.sd.cn/archives/1657/)
