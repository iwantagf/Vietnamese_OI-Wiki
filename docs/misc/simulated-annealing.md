## Giới thiệu

Simulated Annealing là một thuật toán ngẫu nhiên hóa. Khi số lượng phương án của một bài toán cực kỳ lớn (thậm chí là vô hạn) và hàm mục tiêu không phải là hàm đơn cực trị (unimodal), chúng ta thường sử dụng Simulated Annealing để giải.

## Giải thích

Theo quá trình của [Thuật toán leo đồi](./hill-climbing.md), ta nhận thấy: đối với một nghiệm không tối ưu ở lân cận nghiệm tối ưu hiện tại, thuật toán leo đồi sẽ bỏ qua nghiệm này ngay lập tức. Tuy nhiên, trong nhiều trường hợp, ta cần chấp nhận nghiệm không tối ưu này để thoát khỏi cực trị địa phương, đó chính là thuật toán Simulated Annealing.

??? note "Tôi luyện (ủ nhiệt) là gì? (Trích từ [Baidu Baike](https://baike.baidu.com/item/%E9%80%80%E7%81%AB/1039313))"
    Tôi luyện (ủ nhiệt) là một quy trình xử lý nhiệt kim loại, trong đó kim loại được nung nóng từ từ đến một nhiệt độ nhất định, giữ trong thời gian đủ lâu, sau đó làm nguội với tốc độ thích hợp. Mục đích là giảm độ cứng, cải thiện khả năng gia công cắt gọt; loại bỏ ứng suất dư, ổn định kích thước, giảm xu hướng biến dạng và nứt gãy; làm mịn hạt tinh thể, điều chỉnh cấu trúc và loại bỏ các khuyết tật tổ chức. Nói chính xác, ủ nhiệt là một quy trình xử lý nhiệt cho vật liệu, bao gồm cả vật liệu kim loại và phi kim loại. Hơn nữa, mục đích ủ nhiệt của các vật liệu mới cũng có những điểm giống và khác so với ủ nhiệt kim loại truyền thống.

Vì quy luật của quá trình ủ nhiệt đưa vào nhiều yếu tố ngẫu nhiên hơn, xác suất tìm được nghiệm tối ưu sẽ tăng lên đáng kể. Do đó, ta có thể mô phỏng quá trình này và coi hàm mục tiêu như hàm năng lượng.

### Quy trình

Tóm tắt ngắn gọn trong một câu: nếu nghiệm của trạng thái mới tốt hơn thì cập nhật đáp án, ngược lại sẽ chấp nhận trạng thái mới với một xác suất nhất định.

Ta định nghĩa nhiệt độ hiện tại là $T$, hiệu năng lượng (giá trị) giữa trạng thái mới $S'$ và trạng thái đã biết $S$ (trạng thái mới được sinh ngẫu nhiên từ trạng thái đã biết) là $\Delta E$ ($\Delta E\geqslant 0$), khi đó xác suất xảy ra chuyển trạng thái (cập nhật nghiệm tối ưu) là

$$
P(\Delta E)=
\begin{cases}
1,                              & S' \text{ is better than } S,\\
\mathrm{e}^\frac{-\Delta E}{T}, & \text{otherwise}.
\end{cases}
$$

**Lưu ý**: Đôi khi, để nghiệm thu được có chất lượng cao hơn, sau khi kết thúc Simulated Annealing, ta sẽ dùng nhiệt độ hiện tại để sinh ngẫu nhiên nhiều trạng thái xung quanh nghiệm vừa tìm được nhằm thử tìm nghiệm tốt hơn (quá trình này tương tự như Simulated Annealing).

### Cách tôi luyện (giảm nhiệt)

Khi thực hiện Simulated Annealing, ta có ba tham số: nhiệt độ ban đầu $T_0$, hệ số giảm nhiệt $d$, và nhiệt độ kết thúc $T_k$. Trong đó $T_0$ là một số khá lớn, $d$ là một số rất gần $1$ nhưng nhỏ hơn $1$, và $T_k$ là một số dương gần $0$.

Đầu tiên đặt nhiệt độ $T=T_0$, sau đó thử một lần chuyển trạng thái theo các bước trên, rồi cập nhật $T=d\cdot T$. Khi $T<T_k$, quá trình Simulated Annealing kết thúc, và nghiệm tối ưu hiện tại chính là nghiệm tối ưu cuối cùng.

Lưu ý rằng để nghiệm chính xác hơn, ta thường không lấy trực tiếp nghiệm hiện tại làm đáp án, mà trong quá trình tôi luyện sẽ duy trì giá trị tối ưu nhất trong tất cả các nghiệm đã gặp.

Trích dẫn một hình ảnh từ [Simulated annealing - Wikipedia](https://en.wikipedia.org/wiki/Simulated_annealing) (khi nhiệt độ giảm dần, các bước nhảy ngày càng ít ngẫu nhiên hơn và nghiệm tối ưu cũng ngày càng ổn định hơn).

![](./images/simulated-annealing.gif)

## Cài đặt

Đoạn mã dưới đây lấy bài toán [「BZOJ 3680」吊打 XXX](https://hydro.ac/p/bzoj-P3680) (tìm điểm Fermat có trọng số của $n$ điểm) làm ví dụ.

```cpp
--8<-- "docs/misc/code/simulated-annealing/simulated-annealing_1.cpp"
```

## Một số kỹ thuật

### Simulated Annealing chia khối { #tôi-luyện-mô-phỏng-chia-khối }

Đôi khi hàm có quá nhiều cực trị, khiến Simulated Annealing khó tìm được nghiệm tối ưu.

Khi đó, ta có thể chia toàn bộ miền giá trị thành nhiều đoạn, chạy Simulated Annealing trên từng đoạn, rồi lấy nghiệm tối ưu nhất.

### Canh thời gian (Time-limiting)

Có hàm `clock()` trả về thời gian chạy của chương trình.

Ta có thể thay `simulateAnneal();` trong hàm chính bằng `while ((double)clock()/CLOCKS_PER_SEC < MAX_TIME) simulateAnneal();`. Bằng cách này, thuật toán sẽ chạy Simulated Annealing liên tục cho đến khi thời gian sử dụng sắp chạm giới hạn thời gian.

Ở đây, `MAX_TIME` là một hằng số tự định nghĩa nhỏ hơn giới hạn thời gian một chút (đơn vị: giây).

## Bài tập

-   [「BZOJ 3680」吊打 XXX](https://hydro.ac/p/bzoj-P3680)
-   [「JSOI 2016」炸弹攻击](https://loj.ac/problem/2076)
-   [「HAOI 2006」均分数据](https://www.luogu.com.cn/problem/P2503)
