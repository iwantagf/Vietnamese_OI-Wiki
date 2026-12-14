author: HeRaNO, Xeonacid, AzurIce

## Cấu trúc

Bắt đầu từ cấu trúc của Heap nhị phân (Binary Heap), nó là một cây nhị phân và là một cây nhị phân hoàn chỉnh, trong mỗi nút lưu trữ một phần tử (hay nói cách khác, có một trọng số).

Tính chất Heap: Trọng số của nút cha không nhỏ hơn trọng số của nút con (Max-Heap). Tương tự, ta có thể định nghĩa Min-Heap. Bài viết này lấy Max-Heap làm ví dụ.

Theo tính chất Heap, gốc cây lưu trữ giá trị lớn nhất (thao tác `getmax` đã được giải quyết).

## Quy trình

### Thao tác chèn

Thao tác chèn là việc thêm một phần tử vào Heap nhị phân, cần đảm bảo sau khi chèn cây vẫn là một cây nhị phân hoàn chỉnh.

Cách đơn giản nhất là chèn vào vị trí ngay sau lá ngoài cùng bên phải ở tầng dưới cùng.

Nếu tầng dưới cùng đã đầy, thì thêm một tầng mới.

Sau khi chèn có thể không thỏa mãn tính chất Heap?

**Điều chỉnh lên (Sift Up)**: Nếu trọng số của nút này lớn hơn trọng số của cha nó, ta hoán đổi chúng, lặp lại quá trình này cho đến khi không còn thỏa mãn điều kiện hoặc đã lên đến gốc.

Có thể chứng minh rằng, sau khi chèn và điều chỉnh lên, không có nút nào khác vi phạm tính chất Heap.

Độ phức tạp thời gian của thao tác điều chỉnh lên là $O(\log n)$.

![Thao tác chèn của Heap nhị phân](./images/binary_heap_insert.svg)

### Thao tác xóa

Thao tác xóa là xóa phần tử lớn nhất trong Heap, tức là xóa nút gốc.

Tuy nhiên nếu xóa trực tiếp, cây sẽ bị tách thành hai Heap, rất khó xử lý.

Vì vậy có thể xét quá trình ngược lại của thao tác chèn, tìm cách chuyển nút gốc xuống vị trí nút cuối cùng rồi xóa trực tiếp.

Tuy nhiên trên thực tế việc này khó làm, phương pháp ta thường dùng là hoán đổi trực tiếp nút gốc với nút cuối cùng.

Khi đó ta xóa trực tiếp nút gốc (lúc này đang ở vị trí nút cuối cùng), nhưng nút gốc mới có thể không thỏa mãn tính chất Heap……

**Điều chỉnh xuống (Sift Down)**: Trong các nút con của nút đó, tìm một nút lớn nhất, hoán đổi với nút đó, lặp lại quá trình này cho đến khi xuống tầng đáy.

Có thể chứng minh rằng, sau khi xóa và điều chỉnh xuống, không có nút nào khác vi phạm tính chất Heap.

Độ phức tạp thời gian $O(\log n)$.

### Tăng trọng số của một nút

Rất hiển nhiên, sau khi sửa đổi trực tiếp, chỉ cần điều chỉnh lên một lần là được, độ phức tạp thời gian là $O(\log n)$.

## Cài đặt

Ta nhận thấy các thao tác giới thiệu ở trên chủ yếu dựa vào hai cốt lõi: điều chỉnh lên và điều chỉnh xuống.

Xét việc dùng một dãy $h$ để biểu diễn Heap. Hai con của $h_i$ lần lượt là $h_{2i}$ và $h_{2i+1}$, $1$ là nút gốc:

![Cấu trúc Heap của h](./images/binary-heap-array.svg)

Mã tham khảo:

```cpp
void up(int x) {
  while (x > 1 && h[x] > h[x / 2]) {
    std::swap(h[x], h[x / 2]);
    x /= 2;
  }
}

void down(int x) {
  while (x * 2 <= n) {
    t = x * 2;
    if (t + 1 <= n && h[t + 1] > h[t]) t++;
    if (h[t] <= h[x]) break;
    std::swap(h[x], h[t]);
    x = t;
  }
}
```

### Dựng Heap

Xét bài toán sau: bắt đầu từ một Heap rỗng, chèn $n$ phần tử vào, không quan tâm thứ tự.

Nếu chèn trực tiếp từng phần tử một sẽ mất thời gian $O(n \log n)$, liệu có cách nào tốt hơn không?

#### Phương pháp 1: Điều chỉnh lên

Bắt đầu từ gốc, thực hiện theo thứ tự BFS.

```cpp
void build_heap_1() {
  for (i = 1; i <= n; i++) up(i);
}
```

Cách làm này thực chất vẫn tương đương với việc chèn từng phần tử một, chỉ là đặt sẵn các phần tử vào mảng trước để cải thiện hằng số. Do đó trong trường hợp xấu nhất, hệ thức truy hồi cho độ phức tạp thời gian của thuật toán là $T(n) = T(n - 1) + \Theta(\log n)$, cộng dồn lại được $T(n) = \Theta(n \log n)$.

#### Phương pháp 2: Điều chỉnh xuống

Lúc này đổi hướng tiếp cận, bắt đầu từ các lá, lần lượt điều chỉnh xuống.

```cpp
void build_heap_2() {
  for (i = n; i >= 1; i--) down(i);
}
```

Hiểu theo một cách khác, mỗi lần «gộp» hai Heap đã được điều chỉnh sẵn, điều này chứng minh tính đúng đắn.

Chú ý rằng các nút lá không cần điều chỉnh, vì vậy có thể bắt đầu điều chỉnh từ vị trí khoảng $n/2$ của dãy, giúp cải thiện hằng số. Theo cách hiểu mỗi lần gộp hai Heap, có thể viết hệ thức truy hồi cho độ phức tạp thời gian của thuật toán là $T(n) = 2T(\dfrac{n}{2}) + O(\log n)$, theo định lý tổng quát (Master Theorem) suy ra $T(n) = \Theta(n)$.

Sở dĩ có thể dựng Heap trong $\Theta(n)$ là vì tính chất Heap rất yếu, Heap nhị phân không phải là duy nhất.

Nếu là điều kiện mạnh như sắp xếp thì khó nói được.

## Ứng dụng

### Cặp Heap đối đỉnh

??? note "[SPOJ RMID2 - Running Median Again](https://www.spoj.com/problems/RMID2/)"
    Duy trì một dãy số, hỗ trợ hai thao tác:
    
    1.  Chèn một phần tử vào dãy
    2.  Xuất ra và xóa trung vị hiện tại của dãy (nếu độ dài dãy là số chẵn, xuất ra trung vị nhỏ hơn)

Bài toán này có thể trừu tượng hóa thêm thành: duy trì động phần tử lớn thứ $k$ trên một dãy, giá trị $k$ có thể thay đổi.

Dạng bài toán này có thể giải quyết bằng **Cặp Heap đối đỉnh** (có thể tránh được sự rườm rà khi viết Cây phân đoạn theo giá trị hay BST).

Cặp Heap đối đỉnh gồm một Max-Heap và một Min-Heap; Min-Heap duy trì các giá trị lớn tức $k$ giá trị lớn nhất (bao gồm cả giá trị lớn thứ $k$), Max-Heap duy trì các giá trị nhỏ tức các số còn lại nhỏ hơn số lớn thứ $k$.

Cấu trúc dữ liệu gồm hai Heap này hỗ trợ các thao tác sau:

-   Duy trì: Khi kích thước của Min-Heap nhỏ hơn $k$, liên tục lấy phần tử đỉnh của Max-Heap ra và chèn vào Min-Heap cho đến khi kích thước của Min-Heap bằng $k$; khi kích thước của Min-Heap lớn hơn $k$, liên tục lấy phần tử đỉnh của Min-Heap ra và chèn vào Max-Heap cho đến khi kích thước của Min-Heap bằng $k$;
-   Chèn phần tử: Nếu phần tử được chèn lớn hơn hoặc bằng phần tử đỉnh của Min-Heap, thì chèn nó vào Min-Heap, ngược lại chèn vào Max-Heap, sau đó duy trì cặp Heap đối đỉnh;
-   Truy vấn phần tử lớn thứ $k$: Phần tử đỉnh của Min-Heap chính là giá trị cần tìm;
-   Xóa phần tử lớn thứ $k$: Xóa phần tử đỉnh của Min-Heap, sau đó duy trì cặp Heap đối đỉnh;
-   Thay đổi giá trị $k$ ($+1/-1$): Dựa theo giá trị $k$ mới để trực tiếp duy trì cặp Heap đối đỉnh.

Hiển nhiên, độ phức tạp thời gian để truy vấn phần tử lớn thứ $k$ là $O(1)$. Do sau khi chèn, xóa hoặc điều chỉnh giá trị $k$, kích thước của Min-Heap chênh lệch với giá trị $k$ kỳ vọng tối đa là $1$, nên mỗi lần duy trì tối đa chỉ cần điều chỉnh một lần phần tử trong Max-Heap và Min-Heap; vì vậy, độ phức tạp thời gian của các thao tác này đều là $O(\log n)$.

??? note "Mã tham khảo"
    ```cpp
    --8<-- "docs/ds/code/binary-heap/binary-heap_1.cpp"
    ```

### Bài tập

-   [SPOJ RMID - Running Median](https://www.spoj.com/problems/RMID)
-   [Luogu P1801 Hộp đen](https://www.luogu.com.cn/problem/P1801)
