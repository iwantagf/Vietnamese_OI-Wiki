## Định lý Pick

Định lý Pick: Cho một đa giác đơn có tất cả các đỉnh đều là điểm nguyên, định lý Pick biểu diễn mối quan hệ giữa diện tích ${\displaystyle A}$ của nó với số điểm nguyên nằm bên trong ${\displaystyle i}$ và số điểm nguyên nằm trên cạnh ${\displaystyle b}$: ${\displaystyle A=i+{\frac {b}{2}}-1}$.

Chứng minh chi tiết: [Pick's theorem](https://en.wikipedia.org/wiki/Pick%27s_theorem)

Định lý có các mở rộng sau:

-   Lấy diện tích của hình tạo bởi các điểm lưới làm một đơn vị. Trên lưới hình bình hành, định lý Pick vẫn đúng. Áp dụng cho lưới tam giác bất kỳ, định lý Pick trở thành ${\displaystyle A=2 \times i+b-2}$.
-   Đối với đa giác không đơn ${\displaystyle P}$, định lý Pick là ${\displaystyle A=i+{\frac {b}{2}}-\chi (P)}$, trong đó ${\displaystyle \chi (P)}$ biểu thị **đặc trưng Euler** của ${\displaystyle P}$.
-   Mở rộng lên không gian nhiều chiều: Đa thức Ehrhart
-   Định lý Pick tương đương với **công thức Euler** (${\displaystyle V-E+F=2}$).

## Một bài tập ví dụ ([POJ 1265](http://poj.org/problem?id=1265))

### Tóm tắt đề bài

Trong hệ tọa độ Đề-các, một robot xuất phát từ một điểm bất kỳ và thực hiện $\textit{n}$ lần di chuyển, mỗi lần di chuyển sang phải $\textit{dx}$ đơn vị, lên trên $\textit{dy}$ đơn vị, cuối cùng tạo thành một đa giác đơn khép kín trên mặt phẳng. Hãy tìm số điểm nguyên trên cạnh, số điểm nguyên bên trong đa giác và diện tích đa giác.

### Lời giải

Bài toán này thực chất sử dụng ba kiến thức sau:

-   Với một đoạn thẳng có hai đầu mút là điểm nguyên, nếu cả $\textit{dx}$ và $\textit{dy}$ đều khác $0$, số điểm nguyên đi qua là $\gcd(\textit{dx}, \textit{dy}) + 1$. Tất nhiên, nếu tính cho cả một đa giác khép kín, điểm cộng thêm đó đã được tính ở cạnh trước rồi nên không cần cộng nữa. Như vậy, số điểm bị phủ bởi một cạnh là $\gcd(\textit{dx},\textit{dy})$, trong đó $\textit{dx},\textit{dy}$ lần lượt là giá trị tuyệt đối của hiệu hoành độ và hiệu tung độ giữa hai đầu mút đoạn thẳng. Nếu $\textit{dx}$ hoặc $\textit{dy}$ bằng $0$, số điểm bị phủ là $\textit{dy}$ **hoặc** $\textit{dx}$.
-   Định lý Pick: Diện tích đa giác đơn trên mặt phẳng có các đỉnh là điểm nguyên = (Số điểm trên cạnh)/2 + Số điểm bên trong - 1.
-   Diện tích của đa giác đơn bằng giá trị tuyệt đối của một nửa tổng các tích có hướng của các cặp vectơ tạo bởi hai đỉnh liên tiếp theo thứ tự và gốc tọa độ (điều này cũng có thể thu được thông qua tích phân xác định). Khi các đỉnh được cho theo thứ tự cùng chiều kim đồng hồ, tổng này mang giá trị âm.

??? note "Code tham khảo"
    ```cpp
    --8<-- "docs/geometry/code/pick/pick_1.cpp"
    ```
