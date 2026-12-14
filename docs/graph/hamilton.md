## Định nghĩa

Đường đi đi qua mọi đỉnh trong đồ thị một lần và chỉ một lần được gọi là đường đi Hamilton.

Chu trình đi qua mọi đỉnh trong đồ thị một lần và chỉ một lần được gọi là chu trình Hamilton.

Đồ thị có chu trình Hamilton được gọi là đồ thị Hamilton.

Đồ thị có đường đi Hamilton nhưng không có chu trình Hamilton được gọi là đồ thị nửa Hamilton.

## Tính chất

Giả sử $G=\langle V, E\rangle$ là đồ thị Hamilton, thì với mọi tập con thực sự khác rỗng $V_1$ của $V$, ta luôn có $p(G-V_1) \leq |V_1|$. Trong đó $p(x)$ là số thành phần liên thông của $x$.

Hệ quả: Giả sử $G=\langle V, E\rangle$ là đồ thị nửa Hamilton, thì với mọi tập con thực sự khác rỗng $V_1$ của $V$, ta luôn có $p(G-V_1) \leq |V_1|+1$. Trong đó $p(x)$ là số thành phần liên thông của $x$.

Đồ thị đầy đủ $K_{2k+1} (k \geq 1)$ chứa $k$ chu trình Hamilton rời nhau theo cạnh, và $k$ chu trình Hamilton rời nhau theo cạnh này chứa tất cả các cạnh trong $K_{2k+1}$.

Đồ thị đầy đủ $K_{2k} (k \geq 2)$ chứa $k-1$ chu trình Hamilton rời nhau theo cạnh, đồ thị thu được sau khi xóa $k-1$ chu trình Hamilton rời nhau theo cạnh này khỏi $K_{2k}$ chứa $k$ cạnh đôi một không kề nhau.

## Điều kiện đủ

Giả sử $G$ là đơn đồ thị vô hướng cấp $n(n \geq 2)$, nếu với mọi cặp đỉnh không kề nhau $v_i, v_j$ trong $G$, ta luôn có $d(v_i)+ d(v_j) \geq n - 1$, thì trong $G$ tồn tại đường đi Hamilton.

Hệ quả 1: Giả sử $G$ là đơn đồ thị vô hướng cấp $n(n \geq 3)$, nếu với mọi cặp đỉnh không kề nhau $v_i, v_j$ trong $G$, ta luôn có $d(v_i)+ d(v_j) \geq n$, thì trong $G$ tồn tại chu trình Hamilton, do đó $G$ là đồ thị Hamilton.

Hệ quả 2: Giả sử $G$ là đơn đồ thị vô hướng cấp $n(n \geq 3)$, nếu với mọi đỉnh $v_i$ trong $G$, ta luôn có $d(v_i) \geq \frac{n}{2}$, thì trong $G$ tồn tại chu trình Hamilton, do đó $G$ là đồ thị Hamilton.

Giả sử $D$ là đồ thị giải đấu cấp $n(n \geq 2)$, thì $D$ có đường đi Hamilton.

Nếu $D$ chứa đồ thị giải đấu cấp $n(n \geq 2)$ làm đồ thị con, thì $D$ có đường đi Hamilton.

Đồ thị giải đấu liên thông mạnh là đồ thị Hamilton.

Nếu $D$ chứa đồ thị giải đấu liên thông mạnh cấp $n(n \geq 2)$ làm đồ thị con, thì $D$ có chu trình Hamilton.
