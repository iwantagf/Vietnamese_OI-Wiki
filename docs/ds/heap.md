author: ouuan, HeRaNO

Heap là một cấu trúc cây mà mỗi nút đều có một khóa, và khóa của mỗi nút đều lớn hơn hoặc bằng / nhỏ hơn hoặc bằng khóa của nút cha.

Heap mà khóa của mỗi nút đều lớn hơn hoặc bằng khóa của nút cha gọi là Min-Heap, ngược lại gọi là Max-Heap. [`priority_queue` trong STL](../lang/csl/container-adapter.md#hàng-đợi-ưu-tiên) thực chất chính là một Max-Heap.

Các thao tác chính mà (Min-)Heap hỗ trợ gồm: chèn một phần tử, truy vấn giá trị nhỏ nhất, xóa giá trị nhỏ nhất, gộp hai Heap, giảm giá trị của một phần tử.

Một số loại Heap mạnh mẽ hơn (Heap có thể gộp / Mergeable Heap) còn có thể hỗ trợ (một cách hiệu quả) thao tác merge, v.v.

Một số loại Heap mạnh hơn nữa còn hỗ trợ tính bền bỉ (Persistent), tức là có thể truy vấn hoặc thao tác trên bất kỳ phiên bản lịch sử nào và tạo ra phiên bản mới.

## Phân loại Heap

|      Thao tác `\` Cấu trúc dữ liệu[^ref4]     |                                        Pairing Heap                                        |  Binary Heap | Leftist Tree |     Binomial Heap    |   Fibonacci Heap   |
| :-------------------------------------------: | :----------------------------------------------------------------------------------------: | :----------: | :----------: | :------------------: | :----------------: |
|                 Chèn (insert)                 |                                           $O(1)$                                           |  $O(\log n)$ |  $O(\log n)$ |  $O(\log n)$[^ref1]  |       $O(1)$       |
|       Truy vấn giá trị nhỏ nhất (find-min)    |                                           $O(1)$                                           |    $O(1)$    |    $O(1)$    | $O(1)$[^ref2][^ref3] |       $O(1)$       |
|       Xóa giá trị nhỏ nhất (delete-min)       |                                     $O(\log n)$[^ref3]                                     |  $O(\log n)$ |  $O(\log n)$ |      $O(\log n)$     | $O(\log n)$[^ref3] |
|                   Gộp (merge)                 |                                           $O(1)$                                           |    $O(n)$    |  $O(\log n)$ |      $O(\log n)$     |       $O(1)$       |
| Giảm giá trị một phần tử (decrease-key)       | $o(\log n)$ (cận dưới $\Omega(\log \log n)$, cận trên $O(2^{2\sqrt{\log \log n}})$)[^ref3] |  $O(\log n)$ |  $O(\log n)$ |      $O(\log n)$     |    $O(1)$[^ref3]   |
|            Hỗ trợ bền bỉ (Persistent)         |                                          $\times$                                          | $\checkmark$ | $\checkmark$ |     $\checkmark$     |      $\times$      |

[^ref1]: Độ phức tạp cho một lần chèn đơn lẻ là $O(\log n)$, nhưng khi có $k$ lần chèn liên tiếp, có thể tạo một Binomial Heap chỉ chứa các phần tử cần chèn rồi gộp với Binomial Heap ban đầu, khi đó độ phức tạp khấu hao là $O(1)$

[^ref2]: Có thể lưu một con trỏ trỏ tới phần tử nhỏ nhất và cập nhật con trỏ này khi thực hiện các thao tác khác, nhờ đó có thể truy vấn với độ phức tạp $O(1)$

[^ref3]: Độ phức tạp là độ phức tạp khấu hao

[^ref4]: Bảng được lấy từ [Wikipedia](https://en.wikipedia.org/wiki/Priority_queue#Summary_of_running_times)

Theo thói quen, khi nhắc đến «Heap» mà không nói rõ thêm thì thường dùng để chỉ Binary Heap.
