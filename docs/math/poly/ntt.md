author: ChungZH, Yukimaikoriya, tigerruanyifan, isdanni, Saisyc, 383494, Tiphereth-A, XuYueming520

## Giới thiệu

**Biến đổi số học** (number-theoretic transform, NTT) là cách cài đặt biến đổi Fourier rời rạc (DFT) trên cơ sở lý thuyết số; **biến đổi số học nhanh** (fast number-theoretic transform, FNTT) là cách cài đặt [biến đổi Fourier nhanh](./fft.md) (FFT) trên cơ sở lý thuyết số.

**Biến đổi số học** là một thuật toán nhanh để tính tích chập (convolution). Các thuật toán phổ biến nhất bao gồm biến đổi Fourier nhanh đã đề cập ở trên. Tuy nhiên, biến đổi Fourier nhanh có một số nhược điểm khi cài đặt; ví dụ, vector dữ liệu phải được nhân với ma trận hệ số phức để xử lý, và phần thực cũng như phần ảo của mỗi hệ số phức là một hàm sin và cos, do đó phần lớn các hệ số là số thực dấu phẩy động, khi tính toán cần thực hiện phép toán dấu phẩy động trên số phức, khiến khối lượng tính toán và sai số đều tương đối lớn.

NTT giải quyết trường hợp nhân đa thức có lấy modulo, có thể nói là hơi bị giới hạn bởi modulo và các số cũng khá lớn. Hiện nay modulo phổ biến nhất là 998244353.

## Kiến thức tiên quyết

Để học biến đổi số học cần các kiến thức tiên quyết: biến đổi Fourier rời rạc, nhóm con sinh (generating subgroup), [căn nguyên thủy](../number-theory/primitive-root.md), logarit rời rạc. Các kiến thức liên quan có thể học ở các trang tương ứng, ở đây không trình bày lại.

## Định nghĩa

### Biến đổi số học

Trong toán học, NTT là biến đổi Fourier rời rạc (DFT) trên một [vành](../algebra/basic.md#vành) bất kỳ. Trong trường hợp trường hữu hạn, nó thường được gọi là biến đổi số học (NTT).

**Biến đổi số học** (NTT) được thực hiện bằng cách đưa biến đổi Fourier rời rạc về $F={\mathbb {Z}/p}$, tập số nguyên modulo số nguyên tố $p$. Đây là một **trường hữu hạn**; chỉ cần $n$ chia hết $p-1$ thì sẽ tồn tại căn bậc $n$ nguyên thủy, nên ta có $p=\xi n+1$ với số nguyên dương $\xi$. Cụ thể, với số nguyên tố $p=qn+1, (n=2^m)$, căn nguyên thủy $g$ thỏa mãn $g^{qn} \equiv 1 \pmod p$; coi $g_n=g^q\pmod p$ là tương đương của $\omega_n$, khi đó nó thỏa mãn các tính chất tương tự, chẳng hạn $g_n^n \equiv 1 \pmod p, g_n^{n/2} \equiv -1 \pmod p$.

Vì ở đây liên quan đến biến đổi số học nên $N$ (để phân biệt với $n$ trong FFT, ta gọi $n$ ở đây là $N$) có thể lớn hơn $n$ trong FFT, nhưng chỉ cần coi $\frac{qN}{n}$ là $q$ ở đây là được, có thể tránh được vấn đề kích thước.

Các trường hợp thường gặp gồm:

$$
p = 167772161 = 5 \times 2^{25}+1, g=3
$$

$$
p = 469762049 = 7 \times 2^{26}+1, g=3
$$

$$
p = 754974721 = 3^2 \times 5 \times 2^{24}+1, g=11
$$

$$
p = 998244353 = 7 \times 17 \times 2^{23}+1, g=3
$$

$$
p = 1004535809 = 479 \times 2^{21}+1, g=3
$$

Tức là $g^{qn}$ tương đương với $\mathrm{e}^{2\pi \mathrm{i} n}$.

Khi lặp đến độ dài $l$ thì $g_l = g^{\frac{p-1}{l}}$, hoặc $\omega_l = g_l = g_N^{\frac{N}{l}} = g^{\frac{p-1}{l}}$.

## Biến đổi số học nhanh

**Biến đổi số học nhanh** (FNTT) là thuật toán nhanh thu được sau khi bổ sung thao tác chia để trị vào biến đổi số học (NTT).

Phương pháp chia để trị được sử dụng trong biến đổi số học nhanh hoàn toàn giống với phương pháp chia để trị của biến đổi Fourier nhanh. Điều này có nghĩa là chỉ cần chỉnh sửa đơn giản mã nguồn của biến đổi Fourier nhanh là có thể thu được mã nguồn của biến đổi số học nhanh.

Trong lập trình thi đấu, thuật ngữ NTT thường được nhắc đến thực chất ám chỉ biến đổi số học nhanh, và nhìn chung mặc định «biến đổi số học» là chỉ «biến đổi số học nhanh».

Logic viết tắt này tương tự như biến đổi Fourier nhanh. Thực tế, thuật ngữ «biến đổi Fourier nhanh» (FFT) là chỉ «biến đổi Fourier rời rạc nhanh» (FDFT), nhưng vì «nhanh» chỉ có thể áp dụng cho trường hợp rời rạc, thậm chí là trường hợp đặc biệt mà bậc của căn đơn vị nguyên thủy là lũy thừa của $2$, chứ không thể áp dụng cho trường hợp liên tục, nên từ «rời rạc» bị lược bỏ, FDFT trở thành FFT, tức là FFT luôn ám chỉ trường hợp rời rạc đặc biệt.

Biến đổi số học hoặc biến đổi số học nhanh là phép toán thực hiện theo nghĩa lấy modulo, không tồn tại trường hợp liên tục mà luôn là rời rạc, nên đương nhiên cũng không cần nhắc đến từ rời rạc.

Trong lĩnh vực thuật toán, các thao tác không tăng tốc thì không có nhiều ý nghĩa. Việc giới thiệu thuật ngữ DFT trong biến đổi Fourier nhanh là vì DFT còn có các ứng dụng cụ thể khác trong lĩnh vực xử lý tín hiệu, xử lý ảnh, đồng thời DFT cũng là nguyên lý hoặc kiến thức tiên quyết của FFT.

Nếu không gây nhầm lẫn, NTT thường được dùng để thay cho FNTT. Để tránh nhầm lẫn, phần dưới đây phân biệt NTT và FNTT.

Mối quan hệ cụ thể giữa DFT, FFT, NTT, FNTT là:

-   Trên cơ sở của DFT và NTT, bổ sung thao tác chia để trị sẽ thu được FFT và FNTT. Phương pháp và nguyên lý của thao tác chia để trị có thể xem trong bài biến đổi Fourier nhanh.

-   Trên cơ sở của DFT và FFT, thay phép cộng và phép nhân số phức bằng phép cộng và phép nhân theo modulo $p$, thường giới hạn giá trị trong khoảng từ $0$ đến $p-1$; đổi căn đơn vị nguyên thủy thành căn đơn vị nguyên thủy cùng bậc theo modulo $p$, với bậc là lũy thừa của $2$, thì sẽ thu được NTT và FNTT.

Do các phép toán được thay thế chỉ liên quan đến phép cộng và phép nhân, nên DFT, FFT, NTT, FNTT có cùng nguyên lý, đều được thực hiện trên vành thỏa mãn phép cộng và phép nhân, không cần đến điều kiện chặt chẽ hơn là thỏa mãn phép chia trên trường.

Thực tế, chỉ cần có căn nguyên thủy, tức phần tử sinh trong lý thuyết nhóm, thì NTT hoặc FNTT theo modulo đó đều có thể thực hiện được. Xét thấy các trường hợp modulo $1$, $2$ và $4$ quá nhỏ, không có ý nghĩa thực tế, với số nguyên tố lẻ $p$ và số nguyên dương $\alpha$, chỉ cần cho trước căn nguyên thủy $g$ theo modulo $p^\alpha$ và $2p^\alpha$, áp dụng cùng phương pháp thì NTT hoặc FNTT vẫn có thể thực hiện được.

## Code mẫu

??? example "[Library Checker - Convolution](https://judge.yosupo.jp/problem/convolution_mod)"
    ```cpp
    --8<-- "docs/math/code/poly/ntt/ntt_1.cpp"
    ```

## Tài liệu tham khảo và đọc thêm

1.  [FWT（快速沃尔什变换）零基础详解 qaq（ACM/OI）](https://zhuanlan.zhihu.com/p/41867199)
2.  [FFT（快速傅里叶变换）0 基础详解！附 NTT（ACM/OI）](https://zhuanlan.zhihu.com/p/40505277)
3.  [Number-theoretic transform(NTT) - Wikipedia](https://en.wikipedia.org/wiki/Discrete_Fourier_transform_%28general%29#Number-theoretic_transform)
4.  [Tutorial on FFT/NTT—The tough made simple. (Part 1)](https://codeforces.com/blog/entry/43499)
5.  [NTT 模板 - BlackJack\_ CSDN 博客](https://blog.csdn.net/blackjack_/article/details/79346433)
